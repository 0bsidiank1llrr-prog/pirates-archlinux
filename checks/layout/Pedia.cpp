// Layout of the pedia's types as the original's instructions address them (pedia/PediaIndex's constructor,
// destructor and Init; pedia/PediaPages). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "menu/PauseMenu.h"
#include "pedia/Pedia.h"
#include "render/Renderer.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(PediaTopicSize, sizeof(PediaTopic) == 0xc);
LAYOUT_CHECK(PediaLinkSize, sizeof(PediaLink) == 8);
LAYOUT_CHECK(PediaPictureSize, sizeof(PediaPicture) == 0x68);
LAYOUT_CHECK(PediaPictureAngles, offsetof(PediaPicture, angles) == 0x20);
LAYOUT_CHECK(PediaPictureAnimation, offsetof(PediaPicture, animation) == 0x2c);
LAYOUT_CHECK(PediaPictureRootPosition, offsetof(PediaPicture, rootPosition) == 0x34);
LAYOUT_CHECK(PediaPictureObject, offsetof(PediaPicture, object) == 0x40);
LAYOUT_CHECK(PediaStyleStackSize, sizeof(PediaStyleStack) == 0x80);
LAYOUT_CHECK(StringKeyMapSize, sizeof(StringKeyMap<int>) == 0x14);

LAYOUT_CHECK(PediaFile, offsetof(Pedia, m_file) == 0x4);
LAYOUT_CHECK(PediaTitlePositions, offsetof(Pedia, m_titlePositions) == 0x48);
LAYOUT_CHECK(PediaTitles, offsetof(Pedia, m_titles) == 0x5c);
LAYOUT_CHECK(PediaTopics, offsetof(Pedia, m_topics) == 0x74);
LAYOUT_CHECK(PediaCamera, offsetof(Pedia, m_spCamera) == 0x78);
LAYOUT_CHECK(PediaNextPage, offsetof(Pedia, m_nextPage) == 0x7c);
LAYOUT_CHECK(PediaCurrentTopic, offsetof(Pedia, m_currentTopic) == 0x80);
LAYOUT_CHECK(PediaOwnsWidgetLibrary, offsetof(Pedia, m_bOwnsWidgetLibrary) == 0x84);
LAYOUT_CHECK(PediaLastCursorX, offsetof(Pedia, m_lastCursorX) == 0x88);
LAYOUT_CHECK(PediaHistory, offsetof(Pedia, m_history) == 0x90);
LAYOUT_CHECK(PediaHistoryPos, offsetof(Pedia, m_historyPos) == 0x6d0);
LAYOUT_CHECK(PediaHistoryLast, offsetof(Pedia, m_historyLast) == 0x6d8);
LAYOUT_CHECK(PediaRecordHistory, offsetof(Pedia, m_bRecordHistory) == 0x6e0);
LAYOUT_CHECK(PediaLinkCount, offsetof(Pedia, m_linkCount) == 0x6e4);
LAYOUT_CHECK(PediaLinks, offsetof(Pedia, m_links) == 0x6e8);
LAYOUT_CHECK(PediaSelectedLink, offsetof(Pedia, m_selectedLink) == 0xd28);
LAYOUT_CHECK(PediaScrollbar, offsetof(Pedia, m_spScrollbar) == 0xd30);
LAYOUT_CHECK(PediaPictureModel, offsetof(Pedia, m_spPictureModel) == 0xd34);
LAYOUT_CHECK(PediaPictureKind, offsetof(Pedia, m_pictureKind) == 0xd38);
LAYOUT_CHECK(PediaPictureAt, offsetof(Pedia, m_picture) == 0xd3c);
LAYOUT_CHECK(PediaIndexShown, offsetof(Pedia, m_bIndexShown) == 0xda4);
LAYOUT_CHECK(PediaLetters, offsetof(Pedia, m_letters) == 0xda8);
LAYOUT_CHECK(PediaLetterCount, offsetof(Pedia, m_letterCount) == 0xdb0);
LAYOUT_CHECK(PediaSortedTopicCount, offsetof(Pedia, m_sortedTopicCount) == 0xdb4);
LAYOUT_CHECK(PediaSortedTopics, offsetof(Pedia, m_sortedTopics) == 0xdbc);
LAYOUT_CHECK(PediaPageTopics, offsetof(Pedia, m_pageTopics) == 0xdc0);
LAYOUT_CHECK(PediaArticleShown, offsetof(Pedia, m_bArticleShown) == 0xdc4);
LAYOUT_CHECK(PediaArticleTitle, offsetof(Pedia, m_articleTitle) == 0xdc8);
LAYOUT_CHECK(PediaLines, offsetof(Pedia, m_lines) == 0xdcc);
LAYOUT_CHECK(PediaLineCount, offsetof(Pedia, m_lineCount) == 0xde4);
LAYOUT_CHECK(PediaLineHeight, offsetof(Pedia, m_lineHeight) == 0xde8);
LAYOUT_CHECK(PediaArticleOverlay, offsetof(Pedia, m_spArticleOverlay) == 0xdec);
LAYOUT_CHECK(PediaStyles, offsetof(Pedia, m_styles) == 0xdf0);
LAYOUT_CHECK(PediaSize, sizeof(Pedia) == 0xe70);

LAYOUT_CHECK(PauseMenuWidgets, offsetof(PauseMenu, m_widgets) == 0x10);
LAYOUT_CHECK(PauseMenuButtons, offsetof(PauseMenu, m_buttons) == 0x18);
LAYOUT_CHECK(PauseMenuButtonShown, offsetof(PauseMenu, m_buttonShown) == 0xc4);
LAYOUT_CHECK(FxWidgetManagerRoot, offsetof(FxWidgetManager, m_root) == 0x4);
LAYOUT_CHECK(FxScrollbarVertical, offsetof(FxScrollbar, m_vertical) == 0x29c);
LAYOUT_CHECK(GameCameraNiCamera, sizeof(NiCamera) == 0x1f4);
LAYOUT_CHECK(GameCameraSize, sizeof(GameCamera) == 0x238);
