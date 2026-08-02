/*
 * ============================================================
 *   main.cpp - KOS Loader / ERPO
 * ============================================================
 *   Rights  : QP ENO
 *   Server  : https://enginehost.org/connect
 *   Version : 1.0.0
 * ============================================================
 *
 *  Entry point for the desktop / CI build of KOS Loader.
 *
 *  On Android the equivalent entry point is a JNI / Substrate
 *  hook injected into the game process.  This file provides
 *  a portable main() so the project compiles and can be
 *  unit-tested on any platform.
 * ============================================================
 */

#include "KOS_Loader.h"
#include "Utils.h"
#include "AutoPlay.h"
#include <iostream>
#include <thread>
#include <chrono>

// ─── Global Definitions required by headers ──────────────────
float                           Width  = 1920.0f;
float                           Height = 1080.0f;
uintptr_t                       libmain = 0;
std::map<std::string, bool>     persistent_bool;
std::map<std::string, float>    persistent_float;
std::map<std::string, int>      persistent_int;
GameManager                     sharedGameManager;
Prediction*                     gPrediction = nullptr;

// ─── AutoPlay static member definitions ──────────────────────
bool           AutoPlay::bAutoPlaying          = false;
bool           AutoPlay::bAutoSpin             = false;
SpinPreset     AutoPlay::spinPreset            = SPIN_CENTER;
bool           AutoPlay::bCushionShot          = true;
AutomationSpeed AutoPlay::automationSpeed      = SPEED_FAST;
PlayStyle      AutoPlay::playStyle             = STYLE_ANIMATED;
Mode           AutoPlay::currentMode           = MODE_AUTO_PLAY;
bool           AutoPlay::bShowAutoPlayLines    = false;
ScanType       AutoPlay::scan                  = FAST;

State          AutoPlay::state                 = IDLE;
HumanState     AutoPlay::humanState            = HUM_IDLE;
bool           AutoPlay::humanShotLocked       = false;
bool           AutoPlay::humanNeedsNomination  = false;
int            AutoPlay::humanNominationPocket = -1;

bool           AutoPlay::g_autoPlayCalculating = false;
bool           AutoPlay::g_PredictionLocked    = false;
Candidate      AutoPlay::g_CurrentCandidate;

Point2D        AutoPlay::lastFailedCuePos      = {-1000.0, -1000.0};
Point2D        AutoPlay::lastSetCuePos         = {-1000.0, -1000.0};

double         AutoPlay::startAngle            = 0.0;
double         AutoPlay::targetAngle           = 0.0;
double         AutoPlay::pendingShotPower      = 0.0;
double         AutoPlay::pendingShotAngle      = 0.0;
double         AutoPlay::startPower            = 0.0;
double         AutoPlay::targetPower           = 0.0;
double         AutoPlay::stateStartTime        = 0.0;
double         AutoPlay::overshootOffset       = 0.0;
double         AutoPlay::currentOvershootTarget= 0.0;

int            AutoPlay::nominationFrameCounter = 0;
int            AutoPlay::frameCounter           = 0;
bool           AutoPlay::bCueBallIsMovingOrDragging = false;

// ─── Utils stub implementations ──────────────────────────────
std::vector<Point2D> getPockets()
{
    // Standard 6-pocket positions in world-space (±TABLE_HALF_WIDTH/HEIGHT)
    return {
        { -TABLE_HALF_WIDTH,  TABLE_HALF_HEIGHT },  // top-left
        {  0.0,               TABLE_HALF_HEIGHT },  // top-mid
        {  TABLE_HALF_WIDTH,  TABLE_HALF_HEIGHT },  // top-right
        {  TABLE_HALF_WIDTH, -TABLE_HALF_HEIGHT },  // bottom-right
        {  0.0,              -TABLE_HALF_HEIGHT },  // bottom-mid
        { -TABLE_HALF_WIDTH, -TABLE_HALF_HEIGHT },  // bottom-left
    };
}

ImVec2 WorldToScreen(Point2D worldPos)
{
    float scaleX = Width  / (TABLE_HALF_WIDTH  * 2.0);
    float scaleY = Height / (TABLE_HALF_HEIGHT * 2.0);
    return {
        static_cast<float>((worldPos.x + TABLE_HALF_WIDTH)  * scaleX),
        static_cast<float>((worldPos.y + TABLE_HALF_HEIGHT) * scaleY)
    };
}

double ShotPowerToPower(double power)
{
    // Linear mapping; real implementation reads from game internals
    return power;
}

bool AllGroupBallsPocketed()
{
    // Stub – always returns false on desktop
    return false;
}

void NativeTouchesBegin(int /*finger*/, float /*x*/, float /*y*/) {}
void NativeTouchesMove (int /*finger*/, float /*x*/, float /*y*/) {}
void NativeTouchesEnd  (int /*finger*/, float /*x*/, float /*y*/) {}

// ─── GameManager stub implementations ────────────────────────
Ball::Classification GameManager::getPlayerClassification() const { return Ball::Classification::ANY; }
uint                 GameManager::getNominatedPocket()       const { return 6; }
int                  GameManager::getPocketNominationMode()  const { return 0; }
Vec2d                GameManager::getShotSpin()              const { return {0.0, 0.0}; }
VisualCue            GameManager::mVisualCue()                     { return VisualCue(); }
EnglishControl       GameManager::mVisualEnglishControl()          { return EnglishControl(); }
StateManager         GameManager::mStateManager()                  { return StateManager(); }

// ─── Stub sub-object implementations ─────────────────────────
bool        StateManager::isPlayerTurn() const { return false; }
double      VisualCue::mPower()          const { return 0.0; }
void        VisualCue::mPower(double)          {}
VisualGuide VisualCue::mVisualGuide()          { return VisualGuide(); }
double      VisualGuide::mAimAngle()     const { return 0.0; }
void        VisualGuide::mAimAngle(double)     {}
void        EnglishControl::mEnglish(Vec2d)    {}
bool        Ball::isOnTable()            const { return false; }
Point2D     Ball::position()             const { return {}; }
Point2D     Ball::velocity()             const { return {}; }
Vec3d       Ball::spin()                 const { return {}; }
Ball        BallCollection::operator[](int)  const { return Ball(); }

const std::vector<Point2D>& TableProperties::mPockets() const
{
    static const std::vector<Point2D> empty;
    return empty;
}

BallCollection& Table::mBalls()           { return m_balls; }
TableProperties Table::mTableProperties() { return TableProperties(); }

// ─── Prediction stub implementations ─────────────────────────
void Prediction::determineShotResult(bool, double, double, Vec2d) {}
void Prediction::determineShotResult(bool, double, double, Vec2d, const Candidate&) {}

// ─── AutoPlay stub implementations ───────────────────────────
void   AutoPlay::Update()          {}
void   AutoPlay::ClearState()      { g_CurrentCandidate.idx = -1; state = IDLE; }
bool   AutoPlay::AreBallsMoving()  { return false; }
void   AutoPlay::setAimAngle(double)  {}
void   AutoPlay::setPower(double)     {}
double AutoPlay::getCurrentPower()    { return 0.0; }
void   AutoPlay::takeShot(double, double, bool) {}
void   AutoPlay::triggerShot()        {}
bool   AutoPlay::IsAnimationActive()  { return false; }
void   AutoPlay::applyAutoSpin()      {}
void   AutoPlay::OpenPowerHandle()    {}
void   AutoPlay::ScanFast(double)     {}
void   AutoPlay::ScanSlow(double)     {}
void   AutoPlay::Shoot(double, double){}
void   AutoPlay::AutoPlaceCueBall()   {}
std::vector<Point2D> AutoPlay::getPockets() { return ::getPockets(); }

// ─── ButtonClicker stub ───────────────────────────────────────
#include "mod/ButtonClicker.h"
void ButtonClicker::Click(ImVec2 position) { ClickPos = position; Active = true; state = PRESSING; m_frameCounter = 0; }
void ButtonClicker::Update()
{
    if (!Active) return;
    m_frameCounter++;
    if (m_frameCounter == m_pressFrame)   NativeTouchesBegin(TouchIndex, ClickPos.x, ClickPos.y);
    if (m_frameCounter == m_releaseFrame) { NativeTouchesEnd(TouchIndex, ClickPos.x, ClickPos.y); Active = false; state = IDLE; m_frameCounter = 0; }
}

// ─── PowerSlider stub ─────────────────────────────────────────
#include "mod/PowerSlider.h"
void PowerSlider::SimulateDrag(ImVec4 sliderRect, double targetPower, float dragSpeed, float releaseZone)
{
    m_rect        = sliderRect;
    m_targetPower = targetPower;
    m_dragSpeed   = dragSpeed;
    m_releaseZone = releaseZone;
    m_currentY    = sliderRect.y;
    m_targetY     = sliderRect.y + sliderRect.w * releaseZone;
    Active        = true;
    state         = DRAGGING;
    m_frameCounter = 0;
    NativeTouchesBegin(TouchIndex, m_rect.x + m_rect.z * 0.5f, m_currentY);
}
void PowerSlider::Update()
{
    if (!Active) return;
    m_frameCounter++;
    if (state == DRAGGING)
    {
        float step = (m_targetY - m_currentY) * m_dragSpeed;
        m_currentY += step;
        NativeTouchesMove(TouchIndex, m_rect.x + m_rect.z * 0.5f, m_currentY);
        if (std::abs(m_currentY - m_targetY) < 1.0f) { state = RELEASE; }
    }
    else if (state == RELEASE)
    {
        NativeTouchesEnd(TouchIndex, m_rect.x + m_rect.z * 0.5f, m_currentY);
        Active = false;
        state  = IDLE;
    }
}

// ─── Main Entry Point ────────────────────────────────────────
int main()
{
    // 1. Initialise the KOS Loader (banner + server connection + auth)
    if (!g_KOSLoader.Initialize())
    {
        std::cerr << "[ERPO] Startup aborted: loader failed to initialise.\n";
        return 1;
    }

    // 2. Initialise the Prediction engine
    Prediction prediction;
    gPrediction = &prediction;

    // 3. Enable the AutoPlay bot
    AutoPlay::bAutoPlaying    = true;
    AutoPlay::automationSpeed = SPEED_FAST;
    AutoPlay::playStyle       = STYLE_ANIMATED;
    AutoPlay::currentMode     = MODE_AUTO_PLAY;
    AutoPlay::bCushionShot    = true;

    std::cout << "[ERPO] AutoPlay initialised.\n";
    std::cout << "[ERPO] Rights : " << KOS_RIGHTS << "\n";
    std::cout << "[ERPO] Server : " << KOS_SERVER_URL << "\n\n";

    // 4. Main loop (on Android this is replaced by a per-frame hook)
    int frame = 0;
    constexpr int MAX_DEMO_FRAMES = 10;

    while (g_KOSLoader.IsConnected() && frame < MAX_DEMO_FRAMES)
    {
        AutoPlay::Update();
        frame++;
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 fps
    }

    std::cout << "[ERPO] Shutting down.\n";
    g_KOSLoader.Disconnect();
    gPrediction = nullptr;
    return 0;
}
