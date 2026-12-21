#pragma once
#include "../widgets/controls.hpp"
#include "pose.hpp"
#include "../widgets/mascot.hpp"
namespace studio {
struct Screen : Controls {
    using Controls::Controls;
    Mascot cat;
    pose::Rig rig;
    int mode = 0, tab = 2, sub = 0, style = 0, profile = 0, dragging = -1;
    float musicStart = 0, referenceTime = 0, zoom = 1, pageStart = -1, yaw = 1.53f, turnAt = 0, turnStart = 0,
          scroll[32]{}, goal[32]{}, posX[20]{}, posY[20]{}, fadeIn = 1, feedback = 0;
    int hud = -1, lastAngle = -1;
    void status();
    bool day = false, hidden = false, compare = false, applyCrop = false;
    unsigned visited[3]{}, popups = 0;
    char search[64]{}, configName[64]{}, notes[1200]{"-- Local notes"};
    S message;
    struct Profile {
        S name, description, author;
        bool favorite = false, removed = false;
        std::map<int, Value> data{};
    };
    std::vector<Profile> profiles = {
        {"Legit Main",
         "Balanced closet settings with smooth AimAssist, subtle Reach, and safe Velocity for main accounts.",
         "jbdsgn", true},
        {"Grim Bypass",
         "Tailored movement, KillAura rotations, and Scaffold presets tuned specifically for GrimAC servers.",
         "vexxed", true},
        {"Anarchy Crystal",
         "Aggressive CrystalAura, Surround, and AutoTotem timings built for high-ping 1.21 anarchy PvP.",
         "nyxie"},
        {"Hypixel Bedwars",
         "Safe bridge Scaffold, BedBreaker, and randomized AutoClicker profile for Watchdog bypasses.",
         "Drexler"},
        {"Mace Smash",
         "Fast AutoMace swaps, Wind Charge launches, and ShieldBreaker settings for 1.21 PvP duels.", "oni"}};
    float transition() const { return smooth((now - pageStart) / .104f); }
    void go(int p) {
        if (tab != p) {
            tab = p;
            sub = 0;
            pageStart = now - .02f;
            held = open = last = listen = -1;
            search[0] = 0;
        }
    }
    void change(int p) {
        mode = p;
        if (p == 1)
            cat = Mascot{};
        go(p == 0 ? 2 : p == 1 ? 1 : 5);
        pageStart = now;
        open = last = held = listen = -1;
        hidden = false;
        search[0] = 0;
    }
    void tell(S s) {
        message = s;
        feedback = now + 1.85f;
    }
    bool config() const { return tab == (mode == 0 ? 6 : 5); }
    bool match(S s) const {
        auto f = [](unsigned char c) { return std::tolower(c); };
        return !*search || std::search(s.begin(), s.end(), search, search + strlen(search),
                                       [&](char a, char b) { return f(a) == f(b); }) != s.end();
    }
    void draw();
    void chrome();
    void content();
    void configs();
    void settings();
    void preview(float x, float y, float width, float height);
    void floating();
    void extra(int id, float x, float y, float width);
    void options(int id, float x, float y, S label);
    void browse(int idx, float x, float y, float width, float height, float limit);
    void label(float x, float y, S name, S hint, float width = 164);
    float card(int id, float x, float y, float full, S name, S description, int icon, bool master = false,
               bool initial = true, bool details = false, bool fold = true);
    void endCard() { pop(); }
    void navCompact();
    void saveProfile();
    void loadProfile(int);
};
} // namespace studio
