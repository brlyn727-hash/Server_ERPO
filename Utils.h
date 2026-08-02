/*
 * ============================================================
 *   Utils.h - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Utility types, constants, and helper functions shared by
 *  all modules of the AutoPlay / KOS Loader system.
 * ============================================================
 */

#pragma once
#include <vector>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include "imgui/imgui.h"

// ─── Basic Type Aliases ───────────────────────────────────────
using uint = unsigned int;
using ptr  = uintptr_t;

// ─── Math Constants ───────────────────────────────────────────
#ifndef M_PI
#define M_PI  3.14159265358979323846
#endif
#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#endif
constexpr double PI = M_PI;

// ─── Table / Ball Constants ───────────────────────────────────
constexpr double BALL_RADIUS       = 2.85;
constexpr double TABLE_HALF_WIDTH  = 130.8;
constexpr double TABLE_HALF_HEIGHT = 72.0;

// ─── Point2D ─────────────────────────────────────────────────
struct Point2D
{
    double x = 0.0, y = 0.0;

    Point2D() = default;
    Point2D(double _x, double _y) : x(_x), y(_y) {}

    Point2D operator+(const Point2D& o) const { return {x + o.x, y + o.y}; }
    Point2D operator-(const Point2D& o) const { return {x - o.x, y - o.y}; }
    Point2D operator*(double s)         const { return {x * s,   y * s};   }

    bool operator==(const Point2D& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Point2D& o) const { return !(*this == o); }

    /// Returns squared length (dot product with self)
    double square() const { return x * x + y * y; }
};

// ─── Vec2d ───────────────────────────────────────────────────
struct Vec2d
{
    double x = 0.0, y = 0.0;
    Vec2d() = default;
    Vec2d(double _x, double _y) : x(_x), y(_y) {}
};

// ─── Vec3d ───────────────────────────────────────────────────
struct Vec3d
{
    double x = 0.0, y = 0.0, z = 0.0;
    Vec3d() = default;
    Vec3d(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {}
};

// ─── NumberUtils ─────────────────────────────────────────────
namespace NumberUtils
{
    /// Strips sub-epsilon floating-point noise from a double value.
    inline double normalizeDoublePrecision(double value)
    {
        // Round to 8 significant decimal places to remove floating-point artifacts
        constexpr double FACTOR = 1e8;
        return std::round(value * FACTOR) / FACTOR;
    }
}

// ─── Global Screen Dimensions ────────────────────────────────
extern float Width;
extern float Height;

// ─── Persistent Settings Maps ────────────────────────────────
extern std::map<std::string, bool>  persistent_bool;
extern std::map<std::string, float> persistent_float;
extern std::map<std::string, int>   persistent_int;

/// String key helper (provides a common point to add obfuscation)
#define O(s) (std::string(s))

// ─── Memory Access Macros (Android ARMv8 / Substrate) ────────
/// Base address of the target game library (set at runtime on Android)
extern uintptr_t libmain;

/// Call a function at an absolute memory address
#define M(ret, addr, ...) reinterpret_cast<ret(*)(__VA_ARGS__)>(addr)

/// Read a typed value from an absolute memory address
#define F(type, addr)     (*reinterpret_cast<type*>(addr))

// ─── Pocket / World Helpers ──────────────────────────────────

/// Returns the six pocket positions in world-space coordinates.
std::vector<Point2D> getPockets();

/// Converts a world-space position to screen (pixel) coordinates.
ImVec2 WorldToScreen(Point2D worldPos);

/// Converts an internal shot-power value to the game's native power scale.
double ShotPowerToPower(double power);

/// Returns true when all balls of the current player's group have been pocketed.
bool AllGroupBallsPocketed();

// ─── Native Touch Input (Android) ────────────────────────────

/// Begin a touch event for the given finger index at (x, y) pixels.
void NativeTouchesBegin(int finger, float x, float y);

/// Move an active touch event for the given finger index to (x, y) pixels.
void NativeTouchesMove(int finger, float x, float y);

/// End a touch event for the given finger index at (x, y) pixels.
void NativeTouchesEnd(int finger, float x, float y);
