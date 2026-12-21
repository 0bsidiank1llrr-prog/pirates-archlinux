#ifndef CORE_PROFILER_H
#define CORE_PROFILER_H

#include <string.h>

#include <string>
#include <vector>

// One timed section (a function-local static named after the function: "FEntity::Update"). Times are timeGetTime
// milliseconds.
struct ProfileRecord {
    explicit ProfileRecord(const char* name) {
        strcpy(m_name, name);
        m_registered = false;
        m_parent = -1;
    }

    char m_name[256];
    int m_calls;
    int m_depth;         // Begin without End yet
    double m_start;      // of the outermost open Begin
    double m_total;
    double m_childTime;  // time in the records whose parent this is
    int m_openRecords;   // records open when this one first ended
    bool m_registered;   // in Profiler::m_records
    int m_parent;        // index in Profiler::m_records of the record open around this one, -1: none or not known yet
};

// The section profiler (one, made on first use). Begin and End do nothing while it is disabled or paused.
class Profiler {
public:
    Profiler();

    static Profiler* Get() {
        if (ms_pInstance == NULL) {
            ms_pInstance = new Profiler;
        }
        return ms_pInstance;
    }
    static void Destroy();

    void SetEnabled(bool enabled) {
        if (m_enabled != enabled) {
            m_enabled = enabled;
        }
    }

    void Begin(ProfileRecord* record);
    void End(ProfileRecord* record);

    // The members called unused are set by the constructor at most and read by nothing in the game (its report is
    // not in the release build).
    unsigned char m_unused00[0x19];
    bool m_enabled;
    float m_unused1C;
    bool m_unused20;
    bool m_paused;
    float m_unused24;
    int m_unused28;
    float m_unused2C;  // FLT_MAX from the constructor: a minimum
    float m_unused30;  // -FLT_MAX: a maximum
    std::vector<ProfileRecord*> m_records;
    std::vector<ProfileRecord*> m_unused44;
    std::string m_unused54;

    static Profiler* ms_pInstance;
};

#endif
