# Независимый аудит String / WideString — Agent A

## Метаданные и границы

| Поле | Значение |
|---|---|
| Репозиторий | `knightofflamingsword-beep/pirates-archlinux` |
| Проверенная ревизия upstream `main` | `d8ce9db8064ca4d7199d87da8f7e764f2db26c4f` |
| Ветка результата | `agent-a/string-usage-audit` |
| Назначение | Независимый технический аудит перед Unicode/UTF-8-миграцией |
| Изменения | Только этот документ |

Этот документ является самостоятельным вариантом аудита Agent A. Он не является копией PR #73 и не претендует на подтверждение каждой его находки.

**Важное ограничение полноты:** в этой работе непосредственно прочитаны реализации и заголовки основных строковых/текстовых компонентов, а также выбранные потребители: `String.h/.cpp`, `TextFile.h/.cpp`, `StringTable.h/.cpp`, `TextFormat.cpp`, `AssetIndex.cpp`, `IniFile.cpp`, `FFont.cpp`, `FxText.cpp`, `FxInputWidgets.cpp`, `TextWrap.cpp`, `SaveGame.cpp`, Linux CMake-конфигурация. Поиск по GitHub code search не вернул индексируемых совпадений, поэтому этот документ **не утверждает**, что все C/C++-файлы репозитория и весь vendor-код построчно классифицированы. Для production-миграции потребуется завершить машинно проверяемую инвентаризацию всех файлов и отдельно проверить vendor boundary.

Номера строк намеренно не приводятся там, где они не были сверены с конкретным blob. Путь, имя функции и проверенная ревизия дают воспроизводимую точку входа без выдуманных line numbers.

## 1. Краткое резюме

В кодовой базе `String` — не Unicode string, а шаблонный контейнер `BasicString<char>`. Он хранит последовательность байтов и не хранит метаданные кодировки. `WideString` — `BasicString<wchar_t>`; в Linux target CMake включает `-fshort-wchar`, поэтому проект намеренно использует 16-битный `wchar_t` ABI. Это даёт UTF-16-подобные code units на границе с wide CRT/Windows API, но не делает `WideString` абстракцией Unicode code points или grapheme clusters.

Самые важные выводы:

1. `Length()`, `Capacity()`, индексы и count-параметры `BasicString<T>` выражены в элементах `T`. Для `String` это байты; для `WideString` — элементы `wchar_t` (в поддерживаемом Linux target 16 бит).
2. Базовые операции `Assign`, `Append`, `Mid`, `Delete`, `GetBuffer`, `ReleaseBuffer` работают с диапазонами элементов и не проверяют границы UTF-8.
3. Набор методов не симметричен: большая часть текстовых методов принимает `char* ` и явно инстанцирована для `String`; для `WideString` явно реализованы отдельные wide-format и narrow/wide conversion методы.
4. `TextFileStream` определяет только BOM-режим. Отсутствие BOM означает 8-bit data, но не определяет, CP1251 это, UTF-8 или произвольные байты. В режиме чтения длина/позиция — элементы загруженного narrow/wide буфера.
5. В runtime уже есть отдельный UTF-8 catalogue path в `StringTable.cpp`: TSV читается как байты, перевод декодируется из UTF-8 в CP1251, а наружу возвращается `String`. Это UTF-8-вход/CP1251-runtime boundary, а не UTF-8-native game text.
6. `FFont`, `FxText`, input widgets и `TextWrap` используют narrow bytes, CRT byte functions и byte offsets. Перевод отображаемого текста на UTF-8 без изменения этих потребителей будет небезопасен.
7. Строковые буферы участвуют в бинарной сериализации (например, `FxText::SaveBinary`) и в форматах ресурсов. В таких местах длина и число записываемых байтов являются частью формата, а не только внутренней деталью контейнера.

**Вывод:** до миграции нужно разделить как минимум четыре домена: opaque byte identifiers/paths, legacy encoded text (сейчас основной русский runtime path — CP1251), UTF-8 text и UTF-16 ABI buffers. Одной заменой типа или кодировки это не решить.

## 2. Текущая архитектура String / WideString

### 2.1. Хранилище BasicString<T>

В `src/core/String.h` объявлен общий шаблон `BasicString<T>` и два alias:

- `String = BasicString<char>`;
- `WideString = BasicString<wchar_t>`.

Перед `m_chars` расположен заголовок `string { int capacity; int length; }`. `Header()` получает его арифметикой указателя: `reinterpret_cast<string*>(m_chars) - 1`.

Обычный блок содержит заголовок и `capacity + 1` элементов `T`; последний элемент предназначен для NUL. Для пустых экземпляров используется общий `g_emptyStringBlock`. Деструктор освобождает только собственный блок и возвращает указатель к общему empty buffer. Само хранилище не содержит поля encoding, ownership tag или вида текста.

В `Reallocate` из `String.cpp` выделяется `(capacity + 1) * sizeof(T) + sizeof(string)`; существующее содержимое копируется вместе с терминатором. Таким образом, capacity/length измеряются элементами, а размер выделения — байтами.

### 2.2. Семантика основных методов

| API | Фактическая единица / эффект | UTF-8 implication |
|---|---|---|
| `Length()` | Сохранённое число элементов `T` | Для `String` — bytes, не code points |
| `Capacity()` | Число элементов содержимого без места под завершающий NUL | Не байтовая ёмкость для wide |
| `SetLength(n)` | Устанавливает длину в элементах; не декодирует и не инициализирует новые данные | Можно получить неполный UTF-8 prefix |
| `Assign(src,n)` | Копирует `n * sizeof(T)` байт через `memmove` | Не проверяет UTF-8 boundary |
| `Append(src,n)` | Добавляет `n` элементов; размер копирования `n * sizeof(T)` | Может склеить некорректные фрагменты |
| `GetBuffer(n)` | Возвращает writable buffer минимум на `n` элементов | Нет контроля encoding |
| `ReleaseBuffer()` | По умолчанию вычисляет длину через `strlen` или `wcslen` | NUL-terminated scan, не Unicode scan |
| `ReleaseBuffer(n)` | Устанавливает длину в элементах; при n>0 записывает NUL в `[n]` | n для String — byte count |
| `Mid/Left/Right` | Выбирают элементы массива | Для UTF-8 могут разрезать последовательность |
| `Delete/Insert` | Сдвигают/вставляют элементы `T` | Byte-offset mutation для String |
| `Find/ReverseFind` | Возвращают позицию элемента либо -1; narrow overload использует CRT byte functions | Результат — byte offset |
| `operator==` | Сравнение через `strcmp`/ `wcscmp` | Не нормализует Unicode и не сравнивает graphemes |
| `Format/FormatV` | CRT formatting в соответствующий буфер | Поведение зависит от narrow/wide CRT и conversion rules |

У `GetBuffer` есть важная деталь: если ёмкости недостаточно, он временно расширяет length для allocation, а затем восстанавливает прежнее значение. Вызывающий код обязан сам заполнить буфер и вызвать `ReleaseBuffer` с корректной длиной. Это low-level API, а не безопасный builder.

### 2.3. Неодинаковый API у String и WideString

Комментарии и explicit instantiations в `String.h/.cpp` показывают, что многие методы существуют только для одного из типов:

- Для `String` специализированы `Tokenize`, `Between`, `Extension`, `Trim`, `EraseAll`, `Insert`, `Replace`, `WordWrap`, `FindWord`, `Unescape`, `ParseInt`, `Encrypt`, `Decrypt` и narrow `Find`.
- Для `WideString` явно присутствуют wide `Format/FormatV`, `AssignNarrow` и wide trim overloads.
- `AssignWide` реализован для преобразования wide → narrow; `AssignNarrow` — для narrow → wide.

Поэтому нельзя считать, что все операции `String` доступны для `WideString` или что их семантика взаимозаменяема.

### 2.4. Преобразования AssignWide / AssignNarrow

В `String.cpp` обе стороны используют CRT formatting:

- `String::AssignWide`: копирует выбранный диапазон в `WideString`, затем выполняет `String::Format("%S", wide.m_chars)`.
- `WideString::AssignNarrow`: создаёт narrow `String`, затем выполняет `WideString::Format(L"%S", narrow.m_chars)`.

Это не self-describing Unicode conversion API. Результат зависит от семантики CRT `%S` и locale/code-page contract, применяемого этим runtime. В коде `WideString::FormatV` есть комментарий, что narrow arguments трактуются как Windows-1251, а numeric formatting — через locale `C`; это следует закрепить тестами на каждой поддерживаемой toolchain-конфигурации.

### 2.5. Форматирование и locale

`String::FormatV` самостоятельно разбирает format string, оценивает размер результата и затем вызывает CRT formatting. Wide formatter также анализирует спецификаторы, включая narrow arguments. `LocaleSwitch` временно меняет глобальную locale category через `setlocale` и восстанавливает сохранённое имя в деструкторе.

В `TextFormat.cpp` конструктор `TextFormatter` на Linux намеренно не вызывает `setlocale(LC_CTYPE, "")`: комментарий объясняет, что глобальная locale ломает case-insensitive сравнение идентификаторов в Turkish/Azeri locale и не требуется для byte-oriented text path. Это означает, что CRT classification/conversion нельзя считать стабильным Unicode layer.

## 3. Карта использования по подсистемам

Таблица ниже отражает проверенные цепочки и известные точки входа, а не исчерпывающий список каждого поля типа `String` во всех 379+ исходниках.

| Подсистема | Основные файлы / функции | Реальное назначение строк | Риск |
|---|---|---|---|
| Базовый контейнер | `src/core/String.h/.cpp`; `BasicString<T>` | Буфер текста, byte ranges, wide buffers, временные данные | **Критический** |
| Потоки текста | `src/core/TextFile.h/.cpp`; `DetectEncoding`, `LoadText`, `ReadLine`, `ReadLineWide`, `ReadLineNarrow` | BOM-selected 8-bit или wide file contents | **Высокий** |
| Каталог локализации | `src/core/StringTable.h/.cpp`; `Open`, `LoadCatalogue`, `Lookup`, `ReadEntry` | UTF-8 TSV source, CP1251 runtime output, legacy STBL payload | **Высокий / критический для формата STBL** |
| Форматирование | `src/core/TextFormat.cpp`; `LoadTokens`, translation/placeholder expansion | Display text плюс ASCII token grammar и numeric arguments | **Высокий** |
| INI / PSE | `src/core/IniFile.cpp`; `Parse`, `Load`, `Save`, `Encrypt`, `Decrypt` | Group/key identifiers, values, numbers, bytewise PSE transform | **Высокий** |
| Индекс ресурсов | `src/core/AssetIndex.cpp`; `ScanArchives`, `OpenArchive`, `Refresh` | Paths, archive names, resource names, case-normalized hash keys | **Критический** |
| Bitmap font | `src/ui/FFont.cpp`; `CreateFromImage`, `ReadGlyphs`, `BuildFontText` | Glyph key list, narrow text bytes, font path | **Критический** |
| UI text widget | `src/ui/FxText.cpp`; `SetText`, `AppendChar`, `GetTextWidth`, binary save/load | Display text bytes and serialized payload | **Критический** |
| Input widgets | `src/ui/FxInputWidgets.cpp`; `FxEditBox`, list item text APIs | User-entered text, cursor/selection positions, UI labels | **Высокий** |
| Перенос/обрезание | `src/core/TextWrap.cpp`; `WordWrap`, `TruncateTextToLine`, `TruncateTextToWidth` | Byte-oriented line layout and ellipsis | **Высокий** |
| Сохранения | `src/game/SaveGame.cpp` и отдельные save serializers | Binary state; часть имён/описаний может быть string payload | **Критический там, где сериализуется raw bytes** |
| Linux ABI | `linux/CMakeLists.txt` | Compatibility build flags, включая `-fshort-wchar` | **Критический для wide ABI** |

## 4. Классификация назначения строк

Один и тот же контейнер используется в разных семантических доменах. Тип сам по себе не позволяет определить, что именно лежит в `String`.

| Категория | Подтверждённые примеры / границы |
|---|---|
| Игровой пользовательский текст | Тексты, передаваемые в `FxText` и `CreateFontText`; значения из `StringTable::Lookup` |
| Интерфейс | `FxText::m_text`, listbox item labels, строки HUD, которые затем измеряются/рисуются FFont |
| Локализация | TSV hash/translation; legacy STBL index и entry payload; TextFormatter token expansion |
| Пути и ресурсы | `AssetIndex::Mount`, `ScanArchives`, `OpenArchive`; имена FPK и файлов |
| Идентификаторы | INI group/key, formatter token names, placeholders, font/resource names |
| Числовые/технические данные | INI values, printf format strings, числовые поля, диагностические сообщения |
| Бинарные/сериализованные данные | FxText binary payload; STBL entries; encrypted PSE bytes; raw save fields |
| Системная интеграция | `wchar_t` buffers, CRT `%S`, locale switching, Linux `-fshort-wchar` |

Нельзя автоматически перекодировать пути, archive names, resource hashes, token grammar и binary payloads как display text. Их правила сравнения, регистра, нормализации и сериализации должны быть отдельными контрактами.

## 5. Байтовая семантика и UTF-8-опасные операции

### 5.1. Базовые операции

В `BasicString<T>` индексы относятся к элементам массива. Для `String` элемент — байт. Поэтому:

- `Mid`, `Left`, `Right`, `Delete`, `Insert`, `AssignSub` и `Append` не знают о UTF-8 continuation bytes.
- `Find`, `FindOneOf`, `ReverseFind`, `strstr`, `strchr`, `strpbrk`, `strlen` возвращают/принимают byte positions.
- `WordWrap`, `Trim`, `CollapseRuns`, `Replace`, `Count`, `FindWord` рассматривают отдельные байты как символы и используют ASCII/CRT punctuation/space rules.
- `ReleaseBuffer()` использует NUL-terminated `strlen`, что измеряет байты до NUL, а не Unicode characters.

Любая операция обрезания или перемещения по произвольному byte offset может разорвать многобайтовую UTF-8-последовательность. Даже если операция не разрывает последовательность, поиск пробела/пунктуации и измерение длины остаются byte-oriented.

### 5.2. CRT и классификация

`String.cpp` оборачивает `isspace`, `isdigit`, `ispunct`, `toupper` и ограничивает аргументы диапазоном EOF/unsigned char. Это защищает от undefined behavior при отрицательном signed char, но не превращает функции в Unicode-aware classification.

В `FFont.cpp` есть отдельная Linux/Russian workaround: CP1251 bytes от `0xC0` считаются printable для русского языка, поскольку LC_CTYPE остаётся `C`. Это прямое свидетельство того, что runtime font path ожидает legacy Cyrillic byte range, а не UTF-8 sequence.

### 5.3. Особые byte contracts

- `String::Encrypt/Decrypt` — bytewise reversible transform; `0xFF` специально обрабатывается как wrap marker при `PIRATES_BUGFIX`. Это не шифрование Unicode code points.
- `TextWrap.cpp` использует ellipsis byte `0x85`, обрезает `String` по byte index и копирует результат в фиксированный `g_strBuffer`.
- `FxText::GetTextWidth(count)` создаёт prefix через `Assign(m_text.m_chars, count)`; count — byte count.
- `FxText::SaveBinary` записывает `m_text.Length()` как длину и затем ровно столько байтов. Изменение значения Length на code points разрушит формат.

## 6. Карта преобразований кодировок

### 6.1. Файлы через TextFileStream

`OpenText` → `DetectEncoding` → `LoadText`:

- BOM `EF BB BF`: при `PIRATES_BUGFIX` выставляется narrow mode и чтение начинается после 3 байт.
- BOM `FF FE` или `FE FF`: включается один и тот же wide mode, пропускаются 2 байта. В `DetectEncoding` нет отдельной ветки byte swapping для UTF-16BE; на little-endian Linux target чтение BE payload непосредственно в `wchar_t` не эквивалентно корректному UTF-16BE decode.
- BOM `00 00 FE FF`: выставляется тот же wide mode и пропускаются 4 байта. Дальше `LoadText` делит byte count на 2 и читает в `wchar_t` buffer; это не полноценная поддержка UTF-32 и не должно описываться как таковая.
- Без распознанного BOM включается narrow mode и чтение начинается с нулевого offset.

Важно: `m_bWide == 0` означает только narrow byte buffer. Он не означает UTF-8. В файле без BOM кодировка из этого класса не определяется. Для UTF-16BE/UTF-32 BOM ветки также нельзя считать доказательством корректного декодирования без endian/width-specific handling.

`ReadLineNarrow` при wide mode читает `WideString`, затем вызывает `AssignWide`; иначе возвращает narrow line без дополнительного decode. `ReadTextLines` использует ту же схему.

### 6.2. Каталог локализации

В `StringTable::Open` путь с расширением `.tsv` выбирает UTF-8 catalogue branch. В этом branch файл читается в `std::string`, затем `LoadCatalogue` разбирает TSV и вызывает `Utf8ToCp1251` для translation field. Полученная std::string копируется в `String` в `Lookup`.

Схема фактического пути:

`strings.tsv UTF-8 bytes → TSV parser → UTF-8 decoder / CP1251 encoder → std::string CP1251 bytes → String → TextFormatter/UI`.

Legacy STBL branch читает binary header/index/entries. `ReadEntry` учитывает `m_wideChars`, фиксированный entry size в bytes и wide payload в 2 bytes per file character; wide entry затем конвертируется через `AssignWide`. Этот бинарный путь нельзя отождествлять с TSV.

### 6.3. INI / PSE

`IniFile::Parse` использует `TextFileStream`; wide line преобразуется через `String::Format("%S", ...)`, narrow line копируется как есть. `IniFile::Load` для `.pse` читает строки, вызывает `Decrypt` и пишет декодированные байты во временный файл. Сохранение выполняет обратный bytewise transform. Это смешивает file encoding boundary и отдельный legacy byte transform; перед миграцией нужно выяснить charset каждого INI/PSE ресурса, а не выводить его из расширения.

### 6.4. Форматирование

`TextFormatter` использует `String` для результата и переменных. Token names/types — ASCII grammar (`__NUM`, `__STR`, `__CHAR`, `__VAR` и т. п.). Display value и syntax marker — разные семантики, хотя представлены одинаковым типом. Numeric formatting и CRT locale policy требуют отдельного контракта.

## 7. WideString, wchar_t и ABI

В Linux CMake target в `linux/CMakeLists.txt` включён `-fshort-wchar`. Это намеренное ABI-соглашение: `sizeof(wchar_t)` на компиляции проекта — 2 байта, в отличие от обычного Linux ABI, где `wchar_t` обычно 4 байта.

Подтверждённые роли:

- `WideString` — контейнер wide code units для UTF-16-like/Windows-compatible операций.
- `TextFileStream::ReadLineWide` читает wide file mode в `WideString`.
- `String::AssignWide` / `WideString::AssignNarrow` переходят между narrow/wide через CRT `%S`.
- `FFont::CreateFromImage` получает список glyph keys как `wchar_t*`, но сам пользовательский текст в `FxText` остаётся `char*`.
- `FFont.cpp` строит `WideString` glyph list из narrow byte sequence через `AssignNarrow`.

Ограничения:

1. 16-битный `wchar_t` — ABI assumption, который должен быть сохранён для всех TU и библиотек, обменивающихся такими буферами.
2. `WideString::Length()` считает 16-bit code units; supplementary code point при корректном UTF-16 представлении занимает surrogate pair (2 элемента).
3. Ни `WideString`, ни `std::wstring` сами по себе не задают normalization, grapheme segmentation, shaping или bidirectional layout.
4. Нельзя менять Linux compile flags или публичные wide interfaces отдельно от vendor/engine ABI audit.
5. Wide CRT conversions не должны оставаться неявным механизмом перевода нового UTF-8 text domain.

## 8. Сквозные цепочки игрового текста

### 8.1. Каталог локализации → UI

`StringTable::Open(.tsv)` → `LoadCatalogue` → `Utf8ToCp1251` → `StringTable::Lookup` → `String` → `TextFormatter` → `FxText` / font text builder.

Подтверждено по `StringTable.cpp`, `TextFormat.cpp`, `FxText.cpp` и `FFont.cpp`. Важное свойство: UTF-8 остаётся на входе catalogue; runtime output — CP1251 byte string.

### 8.2. Текстовый ресурс → игровой потребитель

`TextFileStream::OpenText` → `DetectEncoding` → `LoadText` → `ReadLine` либо `ReadLineWide` → при необходимости `AssignWide` → `String` → caller.

Путь не устанавливает encoding для файла без BOM. Каждый caller, который использует narrow line как текст, наследует внешний convention ресурса.

### 8.3. Строка → форматирование → UI

`TextFormatter` хранит format/output в `String`, разбирает token grammar, расширяет placeholders и передаёт готовый текст UI. Маркеры токенов ASCII, но значения переменных могут быть пользовательским текстом. Их кодировка должна быть известна до объединения.

### 8.4. Font glyph lookup → geometry

`FFont` получает glyph key list в wide buffer, но `FxText` передаёт display text как `const char*`. Из `FFont.cpp` видны byte-oriented printable checks и explicit CP1251 Cyrillic handling на Linux. Следовательно, путь измерения/отрисовки нельзя считать UTF-8 decoder pipeline. При переходе нужен отдельный Unicode text iterator/glyph mapping/layout layer.

### 8.5. User input

`FxInputWidgets.cpp` реализует edit/list widgets и хранит item text в интерфейсе через `FxText`. В проверенных участках видны API с `char*`, `strlen`, `strcpy` и integer offsets. Полный platform event/IME path здесь не подтверждён: перед миграцией требуется отдельно проследить SDL/Windows text input events, composition, cursor and selection update. Не следует делать вывод, что IME отсутствует во всём проекте только по этому файлу.

## 9. Бинарные и ресурсные контракты

### 9.1. FxText

`FxText::SaveBinary` записывает `fontPathLength`, font path bytes, `textLength = m_text.Length()`, затем ровно `textLength` байтов текста и flags. `LoadBinary` читает обратно тот же layout. Изменение кодировки/единицы длины без versioning сделает старые бинарные UI streams несовместимыми.

### 9.2. STBL

Legacy STBL имеет header, hash index и entry records. В `StringTable::ReadEntry` длина записи читается отдельно, payload byte size зависит от `m_wideChars`; фиксированный slot size — bytes. Новый Unicode representation требует новой версии/адаптера, а не переинтерпретации старого payload.

### 9.3. AssetIndex

`AssetIndex.cpp` нормализует separators, использует uppercase/case-insensitive filename operations и CRC/hash identity для ресурсов. Это resource identity contract, не текстовая локаль. Нельзя автоматически нормализовать Unicode paths или менять case-folding/hash без проверки существующих FPK и loose asset names.

### 9.4. Save data

`SaveGame.cpp` содержит raw binary read/write paths и версионированное расширение save chunks. Этот файл сам по себе не подтверждает, что все игровые имена сериализуются как String, но показывает, что save compatibility — отдельный протокол. Для каждой конкретной строки в save необходимо установить writer/reader, длину, charset и backward compatibility до изменения.

## 10. Матрица рисков

| Компонент | Риск | Почему |
|---|---|---|
| `BasicString<T>` API | **Критический** | Общая семантика Length/index/count; широкое использование и отсутствие encoding metadata |
| `StringTable` / `TextFormatter` | **Высокий** | Hash/translation boundary, CP1251 runtime, token syntax и mixed arguments |
| `TextFileStream` | **Высокий** | BOM-only detection; narrow mode не идентифицирует charset; wide conversion зависит от CRT |
| `FFont` / `FxText` | **Критический** | Byte glyph lookup, byte measurement, raw binary text serialization |
| `FxInputWidgets` | **Высокий** | Byte offsets и C-string API; нужно проверить IME и grapheme-aware cursor |
| `TextWrap` / Pedia-like layout | **Высокий** | Byte truncation/wrapping и legacy punctuation/ellipsis bytes |
| `AssetIndex` | **Критический** | Resource names, archive paths and hashes must remain stable |
| `IniFile` / `.pse` | **Высокий** | Mixed narrow/wide input, CRT conversions and bytewise transform |
| `WideString` ABI | **Критический** | `-fshort-wchar` required for binary/interface compatibility |
| Python localization tooling | **Низкий/средний** | Может работать с Unicode str независимо, но output encoding/runtime contract остаётся внешним |

## 11. Рекомендуемая последовательность миграции

1. **Закрепить baseline и fixtures.** Зафиксировать точный SHA, реальные CP1251/UTF-8/UTF-16 samples, STBL/FNT/FxText/save fixtures и ожидаемые byte-for-byte результаты.
2. **Описать типовые домены.** Явно различить `ByteString`/opaque IDs, CP1251 legacy text, UTF-8 display text, UTF-16 ABI buffer, serialized byte payload и filesystem path. Имена — пример; окончательные типы выбрать архитектурно.
3. **Сохранить старый String contract.** Не менять `String::Length` или его индексные методы задним числом. Любая legacy операция должна продолжить работать в bytes.
4. **Ввести явные codecs.** UTF-8 validation/iteration, CP1251 encode/decode с политикой unmappable input, UTF-16LE/BE adapters, invalid sequence behavior и NUL policy. Не полагаться на process-global locale.
5. **Отделить catalogue syntax от values.** Hash keys и placeholders остаются отдельным ASCII/opaque domain; переведённые values получают явный UTF-8 type. Перевести lookup/formatter на boundary types до UI.
6. **Перевести text stream boundary.** BOM/manifest policy должна точно определять encoding; для BOM-less ресурса нужен явный convention/metadata, а не эвристика.
7. **Обновить font/layout.** Unicode code point decoding, glyph fallback, metrics, shaping/bidi policy, grapheme-aware wrapping/truncation и сохранение старых font resources через adapter.
8. **Обновить input отдельно.** Platform text input/IME commit, cursor/selection positions и grapheme deletion; hotkeys/key names оставить отдельным ASCII path.
9. **Сохранить бинарную совместимость.** STBL/FNT/FxText/save/resource identity либо читаются legacy adapters, либо получают versioned format. Запрещено менять только длину/encoding без version marker.
10. **Постепенный rollout.** На каждом этапе проверять round-trip старого ресурса, UI display, save/reload и regression fixtures.

### Что можно развивать независимо

- Python tooling и source catalogue редактор — если их output contract явно отделён от runtime.
- Диагностические/новые tool-only сообщения, не попадающие в legacy game String.
- ASCII-only token grammar, command names и key identifiers, если они остаются в byte domain.
- Numeric formatting после фиксации locale policy.

### Что нельзя безопасно переводить независимо

- FFont и FxText без нового display-text/glyph/layout contract.
- StringTable output без TextFormatter и его consumers.
- TextFileStream decoding без аудита всех callers и BOM-less resources.
- Save/resource writers без backward-compatibility/versioning design.
- WideString ABI без единой настройки компиляции и vendor boundary audit.

## 12. Вопросы для архитектурного решения

1. Какой тип представляет новый display text: UTF-8 bytes с Unicode API или отдельный owning text type?
2. Остаётся ли `String` строго byte-oriented навсегда?
3. Какие операции обязаны быть доступны для bytes, code points и grapheme clusters?
4. Каковы правила invalid UTF-8, invalid CP1251 input, unpaired UTF-16 surrogates и embedded NUL?
5. Где определяется encoding BOM-less resource: manifest, per-format rule или отдельный caller contract?
6. Сохраняются ли существующие StringTable hashes и как отделяются lookup keys от translated values?
7. Как долго поддерживаются CP1251 loose resources и legacy STBL?
8. Как версионируются FxText, STBL, FNT и save payloads?
9. Что является font key: Unicode scalar, legacy byte, glyph ID или shaped glyph index?
10. Какие Unicode features обязательны: combining marks, non-BMP, bidi, shaping, variation selectors?
11. Какой API отвечает за IME composition на Windows/Linux?
12. Какие операции над cursor/selection должны быть grapheme-aware?
13. Как сохраняется идентичность FPK/archive/resource names и их hashes?
14. Где остаётся 16-bit wchar ABI и какие vendor interfaces требуют его?
15. Как гарантируется locale-independent numeric formatting and case handling?
16. Какие round-trip tests проверяют полный путь resource → decode → UI → save → reload?

## 13. Что ещё требуется для закрытия полного аудита

Этот документ сознательно отделяет подтверждённые цепочки от непроверенных областей. Перед тем как считать инвентаризацию исчерпывающей, нужно:

- прогнать воспроизводимый repository-wide scan по всем `.cpp/.h` (включая test/tool trees), сохранить список файлов и search expressions;
- для каждого значимого результата открыть контекст, отделить реальные строковые операции от математических `Length()` и unrelated `memcpy`;
- построить usage index по полям/параметрам `String`, а не только по упоминаниям имени типа;
- проверить все вызовы с `char*`, `const char*`, `wchar_t*`, `const wchar_t*` на границах подсистем;
- отдельно исследовать Gamebryo/Miles/D3DX реализации и сериализацию, не экстраполируя контракт по одному public header;
- проверить конкретные ресурсные и save samples, поскольку чтение writer/reader не доказывает содержимое всех shipped files.

Пока эти пункты не выполнены, корректный статус — **архитектурный аудит ключевых first-party string/text paths, не исчерпывающий vendor/repository census**.

## Методика и просмотренные файлы

Проверенные исходники на SHA `d8ce9db8064ca4d7199d87da8f7e764f2db26c4f`:

- `src/core/String.h`, `src/core/String.cpp`
- `src/core/TextFile.h`, `src/core/TextFile.cpp`
- `src/core/StringTable.h`, `src/core/StringTable.cpp`
- `src/core/TextFormat.cpp`
- `src/core/AssetIndex.cpp`
- `src/core/IniFile.cpp`
- `src/core/TextWrap.cpp`
- `src/ui/FFont.cpp`
- `src/ui/FxText.cpp`
- `src/ui/FxInputWidgets.cpp`
- `src/game/SaveGame.cpp`
- `linux/CMakeLists.txt`

Никакие production sources, тесты, API, ресурсы, saves или build configuration не изменялись.
