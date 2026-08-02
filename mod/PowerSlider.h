/*
 * ============================================================
 *   mod/PowerSlider.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Simulates dragging the in-game power bar to apply a desired
 *  shot power using native touch events.
 * ============================================================
 */

#pragma once
#include "../Utils.h"

// ═══════════════════════════════════════════════════════════════
// ── PowerSlider ──
// ═══════════════════════════════════════════════════════════════
class PowerSlider
{
public:
    // ── State Machine Enum ────────────────────────────────────
    enum State
    {
        IDLE     = 0, ///< No active drag sequence
        DRAGGING = 1, ///< Touch-move in progress
        RELEASE  = 2, ///< Touch-up sent, finishing
    };

    PowerSlider() = default;

    // ── Public Interface ─────────────────────────────────────

    /// Begin a simulated drag of the power slider.
    ///
    /// @param sliderRect   Bounding rect of the power bar: ImVec4(x, y, w, h).
    /// @param targetPower  Desired shot power in internal units (0–666).
    /// @param dragSpeed    Fraction of the drag range covered per update (0–1).
    /// @param releaseZone  Fraction from the top at which to release the touch.
    void SimulateDrag(ImVec4 sliderRect, double targetPower,
                      float  dragSpeed,  float  releaseZone);

    /// Per-frame update; drives the drag state machine.
    void Update();

    // ── Public State ─────────────────────────────────────────

    /// True while a drag sequence is in progress.
    bool Active = false;

    /// The touch-slot index used for this slider.
    int TouchIndex = 8;

    /// Current state of the drag sequence.
    State state = IDLE;

private:
    ImVec4 m_rect         = {};
    double m_targetPower  = 0.0;
    float  m_dragSpeed    = 0.5f;
    float  m_releaseZone  = 0.5f;
    float  m_currentY     = 0.0f;
    float  m_targetY      = 0.0f;
    int    m_frameCounter = 0;
};
