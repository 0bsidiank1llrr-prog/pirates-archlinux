#pragma once

#include "game/NameTableStructure.h"

#include <string>
#include <utility>
#include <vector>

// The one transaction boundary used by the Modern UTF-8 importer and regression tests.
// A source is accepted only after decoding and the complete table structure both succeed.
class NameTableReader {
public:
    using Lines = std::vector<std::string>;

    struct Diagnostics {
        std::string primaryStage;
        std::string primaryCause;
        std::string fallbackStage;
        std::string fallbackCause;
        bool usedFallback = false;
    };

    template <typename ReadPrimary, typename ReadFallback>
    static bool Open(
        const char* primaryPath,
        const char* fallbackPath,
        NameTableStructure::Kind kind,
        ReadPrimary readPrimary,
        ReadFallback readFallback,
        NameTableStructure::ParsedTable& output,
        Diagnostics& diagnostics) {
        diagnostics = Diagnostics{};
        Lines lines;
        NameTableStructure::ParsedTable staged;
        std::string stage;
        std::string cause;

        if (readPrimary(primaryPath, lines, stage, cause)) {
            stage = "structure validation";
            if (NameTableStructure::Parse(kind, lines, staged, cause)) {
                output = std::move(staged);
                return true;
            }
            cause = "table structure rejected: " + cause;
        }
        diagnostics.primaryStage = stage;
        diagnostics.primaryCause = cause;

        lines.clear();
        staged = NameTableStructure::ParsedTable{};
        stage.clear();
        cause.clear();
        if (readFallback(fallbackPath, lines, stage, cause)) {
            stage = "structure validation";
            if (NameTableStructure::Parse(kind, lines, staged, cause)) {
                diagnostics.usedFallback = true;
                diagnostics.fallbackStage = "validated";
                output = std::move(staged);
                return true;
            }
            cause = "table structure rejected: " + cause;
        }
        diagnostics.fallbackStage = stage;
        diagnostics.fallbackCause = cause;
        return false;
    }
};
