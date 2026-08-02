/*
 * ============================================================
 *   KOS LOADER - Server ERPO
 * ============================================================
 *   Server  : https://enginehost.org/connect
 *   Rights  : QP ENO
 *   Version : 1.0.0
 * ============================================================
 */

#pragma once
#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <functional>
#include <random>
#include <sstream>
#include <iomanip>

// ─── Server Configuration ────────────────────────────────────
#define KOS_SERVER_URL   "https://enginehost.org/connect"
#define KOS_SERVER_HOST  "enginehost.org"
#define KOS_SERVER_PATH  "/connect"
#define KOS_SERVER_PORT  443
#define KOS_LOADER_NAME  "KOS Loader"
#define KOS_RIGHTS       "QP ENO"
#define KOS_VERSION      "1.0.0"

// ─── KOS Session ─────────────────────────────────────────────
struct KOSSession
{
    std::string sessionToken;   ///< Token returned by the server after auth
    std::string deviceId;       ///< Unique identifier for this device / install
    bool        authenticated = false;
    long long   expiryEpoch   = 0; ///< Unix timestamp when the token expires
};

// ─── KOS Loader Class ────────────────────────────────────────
class KOSLoader
{
public:

    // ── Constructor ──────────────────────────────────────────
    KOSLoader()
        : m_Connected(false),
          m_ServerURL(KOS_SERVER_URL)
    {
        m_Session.deviceId = GenerateDeviceId();
    }

    // ── Destructor ───────────────────────────────────────────
    ~KOSLoader()
    {
        Disconnect();
    }

    // ── Initialize & Connect to Server ───────────────────────
    bool Initialize()
    {
        PrintBanner();

        std::cout << "[KOS] Connecting to server: " << m_ServerURL << "\n";
        std::cout << "[KOS] Device ID : " << m_Session.deviceId << "\n";

        if (!ConnectToServer())
        {
            std::cerr << "[KOS] ERROR: Failed to connect to " << m_ServerURL << "\n";
            return false;
        }

        m_Connected = true;
        std::cout << "[KOS] Connection established successfully.\n";

        if (!Authenticate())
        {
            std::cerr << "[KOS] ERROR: Authentication failed.\n";
            m_Connected = false;
            return false;
        }

        std::cout << "[KOS] Session token : " << m_Session.sessionToken << "\n";
        std::cout << "[KOS] Loader is ready.\n\n";
        return true;
    }

    // ── Disconnect from Server ────────────────────────────────
    void Disconnect()
    {
        if (m_Connected)
        {
            std::cout << "[KOS] Disconnecting from server...\n";
            m_Session.authenticated = false;
            m_Session.sessionToken.clear();
            m_Connected = false;
        }
    }

    // ── Connection / Session Queries ─────────────────────────
    bool IsConnected()     const { return m_Connected; }
    bool IsAuthenticated() const { return m_Session.authenticated; }

    const std::string& GetServerURL()    const { return m_ServerURL; }
    const KOSSession&  GetSession()      const { return m_Session; }

    // ── Run Loader Main Loop ──────────────────────────────────
    void Run()
    {
        if (!m_Connected || !m_Session.authenticated)
        {
            std::cerr << "[KOS] Cannot run: not connected / not authenticated.\n";
            return;
        }

        std::cout << "[KOS] Loader running...\n";

        while (m_Connected)
        {
            Tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    // ── Optional per-tick callback ───────────────────────────
    void SetTickCallback(std::function<void()> cb) { m_TickCallback = cb; }

private:

    bool        m_Connected;
    std::string m_ServerURL;
    KOSSession  m_Session;
    std::function<void()> m_TickCallback;

    // ── Internal: Generate a pseudo-unique device ID ──────────
    static std::string GenerateDeviceId()
    {
        std::random_device rd;
        std::mt19937_64    gen(rd());
        std::uniform_int_distribution<uint64_t> dist;
        std::ostringstream oss;
        oss << std::hex << std::setw(16) << std::setfill('0') << dist(gen);
        return oss.str();
    }

    // ── Internal: Connect to enginehost.org ───────────────────
    bool ConnectToServer()
    {
        /*
         *  Production implementation should open an HTTPS connection to:
         *      https://enginehost.org/connect
         *
         *  Recommended libraries:
         *    - libcurl  (curl_easy_setopt / curl_easy_perform)
         *    - Boost.Asio + Beast (async WebSocket / HTTP)
         *    - cpp-httplib (header-only, easy to integrate)
         *
         *  The stub below always succeeds so that the project compiles
         *  and runs on desktop without a live server.
         */
        return true;
    }

    // ── Internal: Authenticate with the server ────────────────
    bool Authenticate()
    {
        /*
         *  Send a POST request to https://enginehost.org/connect with:
         *    { "deviceId": "<m_Session.deviceId>", "version": KOS_VERSION }
         *
         *  On success the server returns:
         *    { "token": "<jwt>", "expiry": <unix_epoch> }
         *
         *  Store the token in m_Session.sessionToken and set
         *  m_Session.authenticated = true.
         *
         *  The stub below generates a placeholder token.
         */
        m_Session.sessionToken  = "stub-token-" + m_Session.deviceId.substr(0, 8);
        m_Session.authenticated = true;
        m_Session.expiryEpoch   = 0; // No expiry in stub
        return true;
    }

    // ── Internal: Per-Frame Tick ──────────────────────────────
    void Tick()
    {
        /*
         *  - Send keep-alive ping to the server every N seconds.
         *  - Process any incoming server messages (config updates, bans, …).
         *  - Re-authenticate if the session token is about to expire.
         */
        if (m_TickCallback)
            m_TickCallback();
    }

    // ── Internal: Print Banner ────────────────────────────────
    void PrintBanner() const
    {
        std::cout << "\n";
        std::cout << " ╔══════════════════════════════════════╗\n";
        std::cout << " ║          " << KOS_LOADER_NAME << "                 ║\n";
        std::cout << " ║  Server  : " << KOS_SERVER_HOST << "       ║\n";
        std::cout << " ║  Rights  : " << KOS_RIGHTS << "                  ║\n";
        std::cout << " ║  Version : " << KOS_VERSION << "                    ║\n";
        std::cout << " ╚══════════════════════════════════════╝\n";
        std::cout << "\n";
    }
};

// ─── Global Loader Instance ───────────────────────────────────
inline KOSLoader g_KOSLoader;
