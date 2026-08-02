/*
 * ============================================================
 *   Prediction.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Declares the shot-prediction engine:
 *    BallData      – snapshot of a single ball during simulation
 *    CollisionData – first-collision result
 *    SceneData     – full scene snapshot after simulation
 *    Prediction    – the simulation engine class
 * ============================================================
 */

#pragma once
#include "Utils.h"
#include "game/GameManager.h"

// Forward declaration to avoid circular include
struct Candidate;

// ═══════════════════════════════════════════════════════════════
// ── BallData ──
// ═══════════════════════════════════════════════════════════════
struct BallData
{
    /// World-space position of the ball at the start of the simulated shot.
    Point2D initialPosition = {0.0, 0.0};

    /// True if the ball was on the table before the shot.
    bool originalOnTable = false;

    /// True if the ball is still on the table after the simulated shot.
    bool onTable = false;

    /// The ball's type classification (solid / stripe / cue / 8-ball …).
    Ball::Classification classification = Ball::Classification::ANY;

    /// Index of the pocket the ball entered (0–5), or -1 if not pocketed.
    int pocketIndex = -1;

    /// Ball number / index in the scene array (0 = cue ball).
    int index = 0;
};

// ═══════════════════════════════════════════════════════════════
// ── CollisionData ──
// ═══════════════════════════════════════════════════════════════
struct CollisionData
{
    /// Pointer to the first ball that the cue ball struck, or nullptr.
    BallData* firstHitBall = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── SceneData ──
// ═══════════════════════════════════════════════════════════════
struct SceneData
{
    /// Maximum number of balls in any billiards variant supported.
    static constexpr int MAX_BALLS = 16;

    /// Snapshot of every ball after the simulated shot.
    BallData balls[MAX_BALLS];

    /// Number of valid entries in balls[].
    int ballsCount = 0;

    /// First-collision result from the most-recent simulation.
    CollisionData collision;
};

// ═══════════════════════════════════════════════════════════════
// ── Prediction ──
// ═══════════════════════════════════════════════════════════════
class Prediction
{
public:
    Prediction()  = default;
    ~Prediction() = default;

    // ── Simulation Results ───────────────────────────────────

    /// Scene data from the most-recent call to determineShotResult().
    SceneData guiData;

    /// When true the engine runs the full multi-bounce simulation instead
    /// of the faster approximate version.
    bool forceFullSimulation = false;

    /// True after determineShotResult() when the first ball struck was
    /// the intended target ball.
    bool firstHitIsTarget = false;

    // ── Simulation API ───────────────────────────────────────

    /// Simulate a shot and store results in guiData.
    ///
    /// @param updateGui    If true, results are also sent to the visual overlay.
    /// @param angle        Shot angle in radians (0 = right, π/2 = up).
    /// @param power        Shot power (0–666 internal units).
    /// @param spin         Cue-ball English (x = side-spin, y = top/back-spin).
    void determineShotResult(bool updateGui, double angle, double power, Vec2d spin);

    /// Overload that accepts a Candidate hint to steer the simulation.
    ///
    /// @param hint   The candidate shot being evaluated; used to set
    ///               firstHitIsTarget correctly without a full re-scan.
    void determineShotResult(bool updateGui, double angle, double power,
                             Vec2d spin, const Candidate& hint);
};

// ─── Global Prediction Instance ──────────────────────────────
extern Prediction* gPrediction;
