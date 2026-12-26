#include "formatter_package_3a_test_support.h"
#include "utf8_name_lifecycle_support.h"

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>

#include "core/TextFormat.h"
#include "core/TextWrap.h"
#include "core/Utf8NamesCodec.h"
#include "game/EventLog.h"
#include "game/GameGlobals.h"
#include "game/Utf8Names.h"
#include "quest/Missions.h"
#include "town/TavernUtf8Chain.h"

namespace {
void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void SetName(NameRecord& record, const std::string& value, int gender, int plural = 0) {
    LifecycleTest::SetRecord(record, value, gender, plural);
}

void Initialize() {
    Package3AReset();
    Package3AResetGameState();
    Package3AInitializeFormatter();
    Package3ASetPlayerNames();

    for (int city = 0; city < CITY_COUNT; ++city) {
        SetName(g_cityNames[city], "LegacyCity" + std::to_string(city),
                city % 2 == 0 ? NG_MALE : NG_FEMALE);
        g_cityStats[city].xPosLo = city * 10;
        g_cityStats[city].yPosLo = city * 10;
        g_cityStats[city].nation = NAT_Spanish;
    }
    SetName(g_playerShipNames[0], "LegacyShip", NG_FEMALE);

    Require(EnsureUtf8NamesInitialized(), "legacy names must initialize the real UTF-8 name store");
    Utf8NamesCodec::Names names = GetUtf8Names();
    names.playerName = "Капитан";
    names.cityNames[3] = "Город Ё";
    names.cityNames[4] = "Медицинский город";
    names.playerShipNames[0] = "Альбатрос";
    Require(SetUtf8Names(names), "test must install validated authoritative UTF-8 names");
    std::memset(g_eventLog, 0, sizeof(g_eventLog));
    std::memset(g_deliveryMissions, 0, sizeof(g_deliveryMissions));
    g_logEventCount = 0;
}

void TestTypedNamesAndRawSeparators() {
    TavernUtf8Chain chain;
    chain.SetText("Captain @PCNAME visits @CITYNAME.", g_playerName, g_cityNames[3]);
    chain.AppendText(" The ship '@SHIPNAME' sails under @NATIONALITY.", g_playerShipNames[0], NAT_Spanish);
    chain.AppendRawLiteral(" -- ");
    chain.AppendText("Cargo @NUM.", 125);
    chain.Wrap(180, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Капитан") != std::string::npos,
            "typed player-name token must use the authoritative UTF-8 name");
    Require(output.find("Город Ё") != std::string::npos,
            "typed city-name token must use the authoritative UTF-8 name");
    Require(output.find("Альбатрос") != std::string::npos,
            "typed ship-name token must use the authoritative UTF-8 name");
    Require(output.find(" -- ") != std::string::npos,
            "raw literal separators must remain in the staged UTF-8 output");
    Require(output.find("125") != std::string::npos,
            "typed numeric token must be formatted");
}

void TestEventLogSink() {
    g_eventLog[0].type = LE_HealthySugarCrop;
    g_eventLog[0].arg1 = 3;

    TavernUtf8Chain chain;
    chain.SetText("Event: ");
    DescribeLogEvent(0, &chain);
    chain.Wrap(180, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Event:") != std::string::npos,
            "EventLog must append to the caller's existing text chain");
    Require(output.find("Город Ё") != std::string::npos,
            "EventLog NameRecord fragments must use authoritative UTF-8 names");
}

void TestDeliveryMissionSink() {
    g_deliveryMissions[1].type = MT_DeliverMedicineMan;
    g_deliveryMissions[1].targetCity = 4;
    g_deliveryMissions[1].ship = 0;

    TavernUtf8Chain chain;
    chain.SetText("Bartender: ");
    const int delivery = DescribeNearbyDeliveryMission(1, 1000, -1, &chain);
    Require(delivery == 1, "delivery helper must choose the nearest valid delivery record");
    chain.Wrap(220, 0);

    const std::string output(g_strBuffer);
    Require(output.find("Bartender:") != std::string::npos,
            "delivery helper must append without replacing the caller's chain");
    Require(output.find("Медицинский город") != std::string::npos,
            "delivery helper must format the target with the authoritative UTF-8 name");
}

void TestDeliverySideEffectsNotReplayed() {
    extern int g_tavernChainSpawnCalls;
    extern int g_tavernChainGetShipNameCalls;

    g_deliveryMissions[1].type = MT_DeliverImmigrants;
    g_deliveryMissions[1].targetCity = 4;
    g_deliveryMissions[1].ship = -1;

    TavernUtf8Chain chain;
    chain.SetText("Bartender: ");
    const int delivery = DescribeNearbyDeliveryMission(1, 1000, -1, &chain);
    Require(delivery == 1, "immigrant delivery helper must select its mission");
    Require(g_tavernChainSpawnCalls == 1,
            "delivery ship producer must run once before formatter publication");
    Require(g_tavernChainGetShipNameCalls == 1,
            "ship-name producer must run once before formatter publication");
    Require(g_deliveryMissions[1].ship == 30 && g_ships[30].nation == NAT_Spanish,
            "delivery mission and launched ship must be assigned once");
    Require((g_ships[30].flags & SF_Rumoured) != 0,
            "the delivery postlude must still mark the ship rumoured");

    // The deliberately undefined CP1251 byte in the scratch ship name makes
    // typed argument conversion fail. Publish must replay text-only callbacks,
    // not re-run SpawnDeliveryMission/GetShipName or other gameplay producers.
    chain.Wrap(220, 0);
    Require(g_tavernChainSpawnCalls == 1 && g_tavernChainGetShipNameCalls == 1,
            "whole-chain legacy fallback must not replay delivery/ship side effects");
    Require(std::string(g_strBuffer).find("Bartender:") != std::string::npos,
            "legacy fallback must preserve the complete existing bartender prefix");
}

void TestLegacyLanguageReplay() {
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    TavernUtf8Chain chain;
    chain.SetText("Legacy ");
    chain.AppendText("formatter ");
    chain.AppendRawLiteral("path");
    chain.Wrap(100, 0);
    Require(std::string(g_strBuffer) == "Legacy formatter path",
            "non-Russian language must replay the complete legacy formatter/raw-buffer chain");
}

void Run(const std::string& scenario) {
    Initialize();
    if (scenario == "typed_names_and_raw_separators") return TestTypedNamesAndRawSeparators();
    if (scenario == "event_log_sink") return TestEventLogSink();
    if (scenario == "delivery_mission_sink") return TestDeliveryMissionSink();
    if (scenario == "delivery_side_effects_not_replayed") return TestDeliverySideEffectsNotReplayed();
    if (scenario == "legacy_language_replay") return TestLegacyLanguageReplay();
    throw std::runtime_error("unknown Package 3D chain scenario: " + scenario);
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("expected exactly one Package 3D chain scenario");
        Run(argv[1]);
        std::cout << "Package 3D chain scenario passed: " << argv[1] << "\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Package 3D chain scenario failed: " << error.what() << "\n";
        return 1;
    }
}
