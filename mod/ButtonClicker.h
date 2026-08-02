/*
 * ============================================================
 *   mod/ButtonClicker.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Simulates a single tap on a UI button using native touch
 *  events.  Used to click pocket-nomination buttons during
 *  automated play.
 * ============================================================
 */

#pragma once
#include "../Utils.h"

// ═══════════════════════════════════════════════════════════════
// ── ButtonClicker ──
// ═══════════════════════════════════════════════════════════════
class ButtonClicker
{
public:
    // ── State Machine Enum ────────────────────────────────────
    enum State
    {
        IDLE     = 0, ///< No active click sequence
        PRESSING = 1, ///< Touch-down sent, waiting to lift
        LIFTING  = 2, ///< Touch-up sent, waiting for cooldown
    };

    ButtonClicker() = default;

    // ── Public Interface ─────────────────────────────────────

    /// Schedule a click at the given screen position.
    /// The click will be executed over the next few Update() calls.
    void Click(ImVec2 position);

    /// Per-frame update; drives the internal state machine and issues
    /// the NativeTouches* calls at the right moments.
    void Update();

    // ── Public State ─────────────────────────────────────────

    /// True while a click sequence is in progress.
    bool Active = false;

    /// The touch-slot index used for this clicker (avoids conflicts with
    /// other simultaneous touches).
    int TouchIndex = 7;

    /// The screen position that was (or will be) clicked.
    ImVec2 ClickPos = {0.0f, 0.0f};

    /// Current state of the click sequence.
    State state = IDLE;

private:
    int   m_frameCounter  = 0;
    int   m_pressFrame    = 5;   ///< Frame on which to send touch-down
    int   m_releaseFrame  = 12;  ///< Frame on which to send touch-up
};
