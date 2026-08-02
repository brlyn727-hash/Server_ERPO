/*
 * ============================================================
 *   ImGui Minimal Stub - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 * ============================================================
 *
 *  This is a minimal ImGui stub header that provides the types
 *  and forward-declarations needed by the AutoPlay system.
 *  In a real Android build, replace this with the actual ImGui
 *  library (Dear ImGui).
 * ============================================================
 */

#pragma once
#include <cstdint>
#include <cmath>
#include <string>
#include <functional>

// ─── ImGui Vector Types ───────────────────────────────────────

struct ImVec2
{
    float x, y;
    ImVec2(float _x = 0.0f, float _y = 0.0f) : x(_x), y(_y) {}
};

struct ImVec4
{
    float x, y, z, w;
    ImVec4(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f, float _w = 0.0f)
        : x(_x), y(_y), z(_z), w(_w) {}
};

// ─── ImGui Color Macro ────────────────────────────────────────
#define IM_COL32(R, G, B, A) \
    ((uint32_t)(A) << 24 | (uint32_t)(B) << 16 | (uint32_t)(G) << 8 | (uint32_t)(R))

// ─── ImGui Window Flags ───────────────────────────────────────
enum ImGuiWindowFlags_
{
    ImGuiWindowFlags_None        = 0,
    ImGuiWindowFlags_NoTitleBar  = 1 << 0,
    ImGuiWindowFlags_NoResize    = 1 << 1,
    ImGuiWindowFlags_NoMove      = 1 << 2,
    ImGuiWindowFlags_NoScrollbar = 1 << 3,
};
typedef int ImGuiWindowFlags;

// ─── ImDrawList Stub ─────────────────────────────────────────
struct ImDrawList
{
    void AddCircleFilled(const ImVec2& /*center*/, float /*radius*/,
                         uint32_t /*col*/, int /*num_segments*/ = 0) {}
    void AddCircle(const ImVec2& /*center*/, float /*radius*/,
                   uint32_t /*col*/, int /*num_segments*/ = 0,
                   float /*thickness*/ = 1.0f) {}
    void AddLine(const ImVec2& /*p1*/, const ImVec2& /*p2*/,
                 uint32_t /*col*/, float /*thickness*/ = 1.0f) {}
};

// ─── ImGui Namespace Stub ────────────────────────────────────
namespace ImGui
{
    inline bool  Begin(const char* /*name*/, bool* /*p_open*/ = nullptr,
                       ImGuiWindowFlags /*flags*/ = 0) { return true; }
    inline void  End() {}
    inline void  Text(const char* /*fmt*/, ...) {}
    inline void  ProgressBar(float /*fraction*/,
                              const ImVec2& /*size*/ = ImVec2(-1, 0),
                              const char*   /*overlay*/ = nullptr) {}
    inline void  SetWindowPos(const ImVec2& /*pos*/) {}
    inline void  SetWindowSize(const ImVec2& /*size*/) {}
    inline double GetTime() { return 0.0; }

    inline ImDrawList* GetBackgroundDrawList()
    {
        static ImDrawList dl;
        return &dl;
    }
}
