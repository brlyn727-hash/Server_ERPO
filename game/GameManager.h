/*
 * ============================================================
 *   game/GameManager.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Declares the game-object wrappers:
 *    Ball, BallCollection, TableProperties, Table,
 *    VisualGuide, VisualCue, EnglishControl, StateManager,
 *    GameManager.
 *
 *  On Android these wrap raw memory pointers into the
 *  game process.  On desktop builds they act as stubs
 *  that allow the project to compile cleanly.
 * ============================================================
 */

#pragma once
#include "../Utils.h"

// ═══════════════════════════════════════════════════════════════
// ── Ball ──
// ═══════════════════════════════════════════════════════════════
class Ball
{
public:
    // ── Classification Enum ───────────────────────────────────
    enum class Classification
    {
        CUE_BALL       = 0, ///< White cue ball
        SOLID          = 1, ///< Solid balls (1-7)
        STRIPE         = 2, ///< Striped balls (9-15)
        EIGHT_BALL     = 3, ///< Black 8-ball
        ANY            = 4, ///< Any valid ball (opening / unassigned)
        NINE_BALL_RULE = 5, ///< 9-ball game rule target
    };

    explicit Ball(void* ptr = nullptr) : m_ptr(ptr) {}

    /// Returns true when this wrapper points to a valid game object.
    explicit operator bool() const { return m_ptr != nullptr; }

    /// True if the ball is currently on the table (not pocketed).
    bool isOnTable() const;

    /// World-space position of the ball's centre.
    Point2D position() const;

    /// Current linear velocity of the ball.
    Point2D velocity() const;

    /// Current angular spin (x, y, z).
    Vec3d spin() const;

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── BallCollection ──
// ═══════════════════════════════════════════════════════════════
class BallCollection
{
public:
    explicit BallCollection(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    Ball operator[](int index) const;

    int Count = 0;

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── TableProperties ──
// ═══════════════════════════════════════════════════════════════
class TableProperties
{
public:
    explicit TableProperties(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Returns a reference to the array of six pocket world positions.
    const std::vector<Point2D>& mPockets() const;

private:
    void*                m_ptr = nullptr;
    std::vector<Point2D> m_pockets; // cached result
};

// ═══════════════════════════════════════════════════════════════
// ── Table ──
// ═══════════════════════════════════════════════════════════════
class Table
{
public:
    explicit Table(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Accessor for the live ball collection.
    BallCollection& mBalls();

    /// Accessor for static table layout (pocket positions, cushion rects).
    TableProperties mTableProperties();

private:
    void*          m_ptr = nullptr;
    BallCollection m_balls;
};

// ═══════════════════════════════════════════════════════════════
// ── VisualGuide ──
// ═══════════════════════════════════════════════════════════════
class VisualGuide
{
public:
    explicit VisualGuide(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Get the current aim angle (radians).
    double mAimAngle() const;

    /// Set the current aim angle (radians).
    void mAimAngle(double angle);

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── VisualCue ──
// ═══════════════════════════════════════════════════════════════
class VisualCue
{
public:
    explicit VisualCue(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Get the current shot power (internal units).
    double mPower() const;

    /// Set the current shot power (internal units).
    void mPower(double power);

    /// Access the visual aiming guide.
    VisualGuide mVisualGuide();

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── EnglishControl ──
// ═══════════════════════════════════════════════════════════════
class EnglishControl
{
public:
    explicit EnglishControl(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Apply English (spin) to the cue ball.
    void mEnglish(Vec2d spin);

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── StateManager ──
// ═══════════════════════════════════════════════════════════════
class StateManager
{
public:
    explicit StateManager(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    /// Returns true when it is the local (bot-controlled) player's turn.
    bool isPlayerTurn() const;

private:
    void* m_ptr = nullptr;
};

// ═══════════════════════════════════════════════════════════════
// ── GameManager ──
// ═══════════════════════════════════════════════════════════════
class GameManager
{
public:
    explicit GameManager(void* ptr = nullptr) : m_ptr(ptr) {}

    explicit operator bool() const { return m_ptr != nullptr; }

    // ── Classification & Rules ───────────────────────────────
    /// Returns the classification (SOLID / STRIPE / EIGHT_BALL / …) of the active player.
    Ball::Classification getPlayerClassification() const;

    /// Returns the nominated pocket index (0–5), or ≥6 when none is nominated.
    uint getNominatedPocket() const;

    /// Returns the pocket-nomination mode:
    ///   0 = no nomination, 1 = 8-ball only, 2 = all shots.
    int getPocketNominationMode() const;

    // ── Shot Controls ────────────────────────────────────────
    /// Returns the current cue-ball spin as set by the English control.
    Vec2d getShotSpin() const;

    /// Access the visual cue (aim angle / power bar).
    VisualCue mVisualCue();

    /// Access the English (spin) control.
    EnglishControl mVisualEnglishControl();

    // ── Table & State ────────────────────────────────────────
    /// The live table object containing all balls.
    Table mTable;

    /// Access the game state manager.
    StateManager mStateManager();

private:
    void* m_ptr = nullptr;
};

// ─── Global Singleton ────────────────────────────────────────
extern GameManager sharedGameManager;
