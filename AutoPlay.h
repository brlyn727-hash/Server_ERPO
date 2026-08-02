/*
 * ============================================================
 *   AutoPlay.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Declares the AutoPlay singleton that orchestrates the
 *  automatic billiards-playing bot:
 *
 *    Enums    : State, HumanState, AutomationSpeed, PlayStyle,
 *               ScanType, Mode, SpinPreset
 *    Structs  : Candidate, FastScanState
 *    Class    : AutoPlay  (all members & methods are static)
 * ============================================================
 */

#pragma once
#include "Utils.h"
#include "game/GameManager.h"
#include "Prediction.h"
#include <vector>
#include <chrono>

// ═══════════════════════════════════════════════════════════════
// ── Top-Level Enums ──
// ═══════════════════════════════════════════════════════════════

/// Main automation state machine
enum State
{
    IDLE                  = 0, ///< Waiting for the player's turn
    SCANNING              = 1, ///< Searching for the best shot
    EXECUTING             = 2, ///< Executing the chosen shot
    NOMINATING            = 3, ///< Clicking the pocket-nomination button
    NOMINATING_HUMAN      = 4, ///< Human-style nomination sequence
    WAITING_FOR_USER_POCKET = 5,///< Waiting for the player to nominate manually
};

/// Human-simulation sub-state machine
enum HumanState
{
    HUM_IDLE             = 0, ///< No animation active
    HUM_THINKING         = 1, ///< Pre-shot delay (think time)
    HUM_OVERSHOOTING     = 2, ///< Moving cue past the target angle
    HUM_CORRECTING       = 3, ///< Correcting back toward the target
    HUM_HOLDING          = 4, ///< Micro-jitter while holding on target
    HUM_STABILIZING      = 5, ///< Final sub-second stabilisation
    HUM_PULLING          = 6, ///< Pulling the power slider
    HUM_DELAY_BEFORE_SHOT = 7,///< Brief pause before releasing the shot
};

/// How fast the bot operates
enum AutomationSpeed
{
    SPEED_HUMAN = 0, ///< Human-simulation timing (slower, harder to detect)
    SPEED_FAST  = 1, ///< Near-instant execution
};

/// Whether to animate the aiming gesture
enum PlayStyle
{
    STYLE_INSTANT  = 0, ///< Set aim / power in a single frame
    STYLE_ANIMATED = 1, ///< Interpolate over multiple frames
};

/// Which scanning algorithm to run when searching for shots
enum ScanType
{
    FAST = 0, ///< Geometry-based candidate pre-selection (very fast)
    SLOW = 1, ///< Full angular sweep (slower, finds more exotic shots)
};

/// Operating mode
enum Mode
{
    MODE_AUTO_PLAY = 0, ///< Bot plays autonomously (aim + shoot)
    MODE_AUTO_AIM  = 1, ///< Bot aims only; player pulls the trigger
};

/// English (spin) preset
enum SpinPreset
{
    SPIN_TOP    = 0, ///< Top-spin
    SPIN_BOTTOM = 1, ///< Back-spin (screw)
    SPIN_LEFT   = 2, ///< Left side-spin
    SPIN_RIGHT  = 3, ///< Right side-spin
    SPIN_CENTER = 4, ///< No spin (centre-ball)
};

// ═══════════════════════════════════════════════════════════════
// ── Candidate ──
// ═══════════════════════════════════════════════════════════════

/// A potential shot identified during the scanning phase.
struct Candidate
{
    int    idx         = -1;   ///< Index of the target ball in SceneData::balls[]
    double angle       = 0.0;  ///< Shot angle in radians
    double score       = 1e18; ///< Lower is better (distance + penalties)
    int    pocketIndex = -1;   ///< Intended pocket (0–5)
    double power       = 0.0;  ///< Required shot power (internal units)
    double distTotal   = 0.0;  ///< Total path length (cue → ball → pocket)
    bool   isBandShot  = false;///< True for bank / combo shots
    double cutAngleCos = 0.0;  ///< cos(cut angle); higher = thinner cut

    bool operator<(const Candidate& o) const { return score < o.score; }
};

// ═══════════════════════════════════════════════════════════════
// ── AutoPlay ──
// ═══════════════════════════════════════════════════════════════
class AutoPlay
{
public:
    // ── Nested Types ─────────────────────────────────────────

    /// Internal state used by ScanFast() across multiple frames.
    struct FastScanState
    {
        std::vector<Candidate> raw;       ///< Geometry-filtered raw candidates
        std::vector<Candidate> evals;     ///< Evaluated (simulated) candidates
        int        evalIndex  = 0;        ///< Next index to evaluate
        Point2D    scanCuePos = {-1000.0,-1000.0}; ///< Cue-ball position at scan start
        bool       isInitiated = false;   ///< True after the first initiation
    };

    // ── Configuration (all static) ───────────────────────────

    static bool           bAutoPlaying;         ///< Master on/off switch
    static bool           bAutoSpin;            ///< Apply spin preset automatically
    static SpinPreset     spinPreset;            ///< Which spin to apply
    static bool           bCushionShot;         ///< Enable bank-shot candidates
    static AutomationSpeed automationSpeed;      ///< Human-like or instant
    static PlayStyle      playStyle;             ///< Instant or animated aim gesture
    static Mode           currentMode;          ///< Auto-play or auto-aim only
    static bool           bShowAutoPlayLines;   ///< Draw prediction overlay
    static ScanType       scan;                 ///< Active scan algorithm

    // ── Runtime State ────────────────────────────────────────

    static State          state;                ///< Main state machine
    static HumanState     humanState;           ///< Human-simulation sub-state
    static bool           humanShotLocked;      ///< Shot is committed for human FSM
    static bool           humanNeedsNomination; ///< Bot must click a pocket button
    static int            humanNominationPocket;///< Pocket to nominate (-1 = none)

    static bool           g_autoPlayCalculating;///< Scanning is in progress this frame
    static bool           g_PredictionLocked;   ///< Prediction locked on current shot
    static Candidate      g_CurrentCandidate;   ///< The shot the bot has committed to

    static Point2D        lastFailedCuePos;     ///< Cue position that yielded no shot
    static Point2D        lastSetCuePos;        ///< Last cue position we aimed from

    static double         startAngle;           ///< Aim angle at the start of animation
    static double         targetAngle;          ///< Desired final aim angle
    static double         pendingShotPower;     ///< Power queued for the next shot
    static double         pendingShotAngle;     ///< Angle queued for the next shot
    static double         startPower;           ///< Power at the start of slider pull
    static double         targetPower;          ///< Desired final power
    static double         stateStartTime;       ///< Time when the current state began
    static double         overshootOffset;      ///< Random overshoot magnitude (rad)
    static double         currentOvershootTarget; ///< Computed overshoot angle

    static int            nominationFrameCounter; ///< Frames since nomination started
    static int            frameCounter;           ///< Total update frames (debugging)
    static bool           bCueBallIsMovingOrDragging; ///< Cue ball is in motion

    // ── Core API ─────────────────────────────────────────────

    /// Per-frame update – drives the entire bot state machine.
    static void Update();

    /// Reset all state ready for the next turn / game.
    static void ClearState();

    /// Returns true while any ball is moving or spinning.
    static bool AreBallsMoving();

    /// Returns the current time in seconds (monotonic clock).
    static double nowSec()
    {
        using namespace std::chrono;
        static const auto epoch = steady_clock::now();
        return duration<double>(steady_clock::now() - epoch).count();
    }

    // ── Aiming & Shot ────────────────────────────────────────

    /// Set the aim angle on the visual cue guide.
    static void setAimAngle(double angle);

    /// Set the shot power on the visual cue.
    static void setPower(double power);

    /// Read back the current shot power.
    static double getCurrentPower();

    /// Queue an animated shot sequence.
    static void takeShot(double angle, double power, bool preserveStartAngle = false);

    /// Trigger the actual game shot via the game engine.
    static void triggerShot();

    /// Returns true while the game's built-in shot animation is playing.
    static bool IsAnimationActive();

    /// Apply the configured spin preset via the English control.
    static void applyAutoSpin();

    /// Open and drag the English control circle to set spin before a shot.
    static void OpenPowerHandle();

    // ── Scanning ─────────────────────────────────────────────

    /// Geometry-based fast scan; populates g_CurrentCandidate when successful.
    static void ScanFast(double angleStep = 0.0);

    /// Full angular sweep scan; slower but finds more difficult shots.
    static void ScanSlow(double angleStep);

    /// Commit to shooting the given angle / power combination.
    static void Shoot(double angle, double power);

    /// Place the cue ball intelligently when it is off the table.
    static void AutoPlaceCueBall();

    // ── Helpers ──────────────────────────────────────────────

    /// Returns world-space positions of all six pockets.
    static std::vector<Point2D> getPockets();
};
