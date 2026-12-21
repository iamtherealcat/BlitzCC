#include "headers/pose.hpp"
#include "headers/screen.hpp"
namespace studio {
void Screen::label(float x, float y, S name, S hint, float width) {
    txt(x, y, name, 13, ink, 1);
    auto q = hint.find('|');
    txt(x, y + 21, hint.substr(0, q), 12, dim);
    if (q != S::npos)
        txt(x, y + 35, hint.substr(q + 1), 12, dim);
}
void Screen::browse(int idx, float x, float y, float width, float height, float limit) {
    auto &io = ImGui::GetIO();
    if (hot(x, y, width, height) && !io.KeyCtrl)
        goal[idx] -= io.MouseWheel * 75;
    goal[idx] = std::clamp(goal[idx], 0.f, limit);
    chase(scroll[idx], goal[idx], 21);
    if (limit < 1)
        return;
    float grip = height * height / (height + limit);
    float u = x + width - 4;
    if (click(u - 5, y, 13, height))
        held = 22000 + idx;
    if (held == 22000 + idx)
        goal[idx] = limit * sat((ImGui::GetMousePos().y - y - grip / 2) / (height - grip));
    box(u, y, 3, height, fade(dim, .04f), 2);
    box(u, y + (height - grip) * scroll[idx] / limit, 3, grip, fade(dim, .25f), 2);
}
float Screen::card(int id, float x, float y, float full, S name, S description, int code, bool master,
                   bool initial, bool details, bool fold) {
    bool selected = !master || state(id, initial).on;
    float k = chase(anim[100 + id % 200], selected, 18);
    float size = full;
    float u = x + 346;
    if (master)
        u -= 40;
    if (details && fold && full > 99)
        u -= 31;
    if (fold && full > 99) {
        auto &v = state(6000 + id);
        if (hit(6000 + id, u - 13, y + 20, 26, 30))
            v.on = !v.on;
        chase(v.k, v.on, 19);
        size = full - (full - 97) * smooth(v.k);
    }
    box(x, y, 386, size, mix(mix(canvas, panel, .62f), panel, k), 13);
    clip(x, y, 386, size);
    symbol(code, x + 34, y + 35, mix(subtle, accent, k));
    txt(x + 55, y + 27, name, 14.4f, mix(dim, ink, k), 1);
    txt(x + 25, y + 60, description, 12.5f, dim);
    if (master)
        toggle(id, x + 331, y + 35, initial);
    if (fold && full > 99) {
        chevron(u, y + 35, 2 * values[6000 + id].k - 1, ink);
        u += 31;
    }
    if (details) {
        if (hit(7000 + id, u - 14, y + 20, 28, 30))
            options(id, u + 1, y + 36, name);
        symbol(11, u, y + 35, mix(subtle, accent, values[7000 + id].hover + (open == id)));
    }
    if (size > 99)
        line(x + 25, y + 98, x + 362, y + 98, fade(dim, .12f));
    return size;
}
void Screen::loadProfile(int index) {
    if (profile == index)
        return;
    auto &dest = profiles[index];
    if (dest.removed)
        return;
    profiles[profile].data.clear();
    for (auto &[id, v] : values)
        if (id < 900 || (id >= 6000 && id < 10000) || id >= 12000)
            profiles[profile].data[id] = v;
    profile = index;
    std::erase_if(values, [](auto &p) {
        return p.first < 900 || (p.first >= 6000 && p.first < 10000) || p.first >= 12000;
    });
    values.insert(dest.data.begin(), dest.data.end());
}
void Screen::saveProfile() {
    if (profile < 0 || profile >= (int)profiles.size())
        return;
    profiles[profile].data.clear();
    for (auto &[key, v] : values)
        if (key < 900 || (key >= 6000 && key < 10000) || key >= 12000)
            profiles[profile].data[key] = v;
    tell("Profile saved locally");
}
void Screen::chrome() {
    float y = Top;
    box(0, y, W, 680, canvas, 20);
    clip(2, y + 2, 1076, 676);
    C tint = mix(canvas, white, day ? 0 : .012f);
    dl->PathLineTo({2, y + 2});
    dl->PathLineTo({792, y + 2});
    dl->PathBezierCubicCurveTo({620, y + 203}, {338, y + 57}, {212, y + 391}, 32);
    dl->PathBezierCubicCurveTo({130, y + 566}, {132, y + 203}, {2, y + 528}, 26);
    dl->PathFillConcave(tint);
    dl->PathLineTo({180, y + 678});
    dl->PathBezierCubicCurveTo({464, y + 309}, {574, y + 817}, {837, y + 593}, 42);
    dl->PathBezierCubicCurveTo({972, y + 443}, {1077, y + 591}, {1077, y + 656}, 24);
    dl->PathLineTo({1067, y + 678});
    dl->PathFillConcave(fade(black, .085f));
    pop();
    logo(64, y + 20);
    auto names = split(mode == 0   ? "Aimbot|Legit|Visuals|World|HUD|Misc|Configs|Settings"
                       : mode == 1 ? "Rage|Legit|Visuals|Movement|Misc|Configs|Skins|Settings"
                                   : "Combat|Visuals|World|Movement|Misc|Configs|Scripts|Settings");
    int icons[] = {0, 1, 2, 3, 4, 5, 6, 7};
    if (mode == 0) {
        icons[3] = 12;
        icons[4] = 13;
        icons[5] = 4;
        icons[6] = 5;
    }
    for (int j = 0; j < 8; j++) {
        float yy = y + (j == 7 ? 553 : 58 + j * 50);
        float h = hover(30 + j, 12, yy, 239, 44), a = chase(anim[j], tab == j, 21);
        box(12, yy, 239, 44, mix(mix(canvas, panel, .62f), panel, h * .55f + a), 10);
        symbol(icons[j], 40, yy + 22, mix(mix(dim, accent, .57f), accent, a + h * .4f));
        txt(58, yy + 15, names[j], 12.9f, mix(dim, ink, a + h * .6f), tab == j);
        C arrow = fade(ink, a);
        float u = 223 - (1 - a) * 8;
        line(u - 2, yy + 17, u + 2, yy + 22, arrow, 1.7f);
        line(u + 2, yy + 22, u - 2, yy + 27, arrow, 1.7f);
        if (click(12, yy, 239, 44))
            go(j);
    }
    box(12, y + 605, 239, 61, mix(canvas, panel, .6f), 10);
    box(23, y + 616, 40, 40, rgb(0x261627), 8);
    avatar(23, y + 616, 40);
    txt(74, y + 619, "oni", 12, ink, 1);
    icon(80, y + 648, 0xf017, 11, dim);
    txt(93, y + 642, "Expires: never", 11, dim);
    box(184, y + 621, 58, 29, fade(accent, .06f), 9);
    icon(199, y + 636, 0xf521, 11, accent);
    mid(223, y + 636, mode ? "dev" : "Pro", 11, accent);
    if (click(12, y + 605, 239, 61))
        change((mode + 1) % 3);
    bool enter = false;
    if (tab != 7) {
        box(264, y + 14, 284, 45, mix(canvas, panel, .6f), 17);
        symbol(8, 290, y + 36, dim);
        if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false))
            ImGui::SetKeyboardFocusHere();
        enter = input(810, 311, y + 14, 143, 45, search, config() ? "Search configs..." : "Search modules...",
                      12.5f, dim, accent);
        edge(264, y + 14, 284, 45, fade(accent, anim[810] * .41f), 17);
        txt(456, y + 30, "CTRL + F", 10.5f, subtle, 1);
        for (int j = 0; j < 4; j++)
            dl->AddCircle({513.f + 7 * (j % 2), y + 32 + 7 * (j / 2)}, 3, subtle, 16, 1.2f);
    }
    if (config()) {
        if (button(840, 760, y + 14, 112, 44, "Add", panel, well, 15, 12, ink))
            show(901, 8, 358, Top + 115, 365, 159);
        if (button(841, 886, y + 14, 174, 44, "+   Create Config", *search ? ink : rgb(0xa9a9ab),
                   mix(ink, accent, .14f), 16, 12, canvas) ||
            enter) {
            snprintf(configName, sizeof configName, "%s", search);
            show(901, 8, 358, Top + 115, 365, 159);
        }
    } else {
        box(811, y + 14, 201, 45, mix(canvas, panel, .6f), 18);
        box(816, y + 19, 156, 35, well, 13);
        symbol(10, 833, y + 36, accent);
        clip(847, y + 17, 115, 38);
        txt(847, y + 29, profiles[profile].data.empty() && profile == 0 ? "Default" : profiles[profile].name,
            12, ink, 1);
        pop();
        chevron(989, y + 36, 1 - 2 * chase(anim[57], open == 900, 20), ink);
        if (click(811, y + 14, 201, 45)) {
            S names;
            for (auto &p : profiles)
                if (!p.removed) {
                    if (!names.empty())
                        names += "|";
                    names += p.name;
                }
            state(900).idx = profile;
            show(900, 0, 811, y + 60, 201, std::min(550.f, 12.f + 35.f * profiles.size()), "", names);
        }
        float h = hover(60, 1021, y + 13, 44, 44);
        dot(1043, y + 35, 21, mix(rgb(0xa9a9ab), white, h));
        symbol(9, 1043, y + 35, rgb(0x1a1b22));
        if (click(1021, y + 13, 44, 44))
            saveProfile();
    }
}
} // namespace studio
namespace studio {
void Screen::content() {
    if (config()) {
        configs();
        return;
    }
    if (tab == 7) {
        settings();
        return;
    }
    const float X = 264, R = 663;
    const int idx = tab + 8 * mode;
    float top = Top + 69;
    if (*search) {
        auto items = split(
            mode == 0
                ? "Aimbot|Silent Aim|Legit|Player ESP|Tracers|Chams|Vehicles|OOF Arrows|Local Player|Sun & "
                  "Sky|Fog & Weather|Ped Changer|HUD|Radar|Features|Camera FOV|Configs|Settings"
                : "Rage|Legit|Aim Assist|Recoil Control System|Triggerbot|Other|Player "
                  "ESP|Chams|World|Movement|Misc|Configs|Skins|Settings");
        int city[] = {0, 0, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 4, 5, 5, 5, 6, 7};
        int cs[] = {0, 1, 1, 1, 1, 1, 2, 2, 2, 3, 4, 5, 6, 7};
        int amount = 0;
        for (int i = 0; i < int(items.size()); i++)
            if (match(items[i])) {
                int target = mode ? cs[i] : city[i];
                if (button(710 + i, X + 399 * (amount % 2), top + 56 * (amount / 2), 386, 45, items[i], panel,
                           well, 10, 14, ink)) {
                    search[0] = 0;
                    go(target);
                    return;
                }
                ++amount;
            }
        if (!amount)
            txt(X, top + 15, "No matching modules", 13, dim);
        return;
    }
    if (mode == 0 && tab == 0) {
        card(10, X, top, 97, "Aimbot", "Lock-on aim assistance.", 1, true, false, true);
        endCard();
        card(11, R, top, 97, "Silent Aim", "Silent server-side aim.", 1, true, false, true);
        endCard();
        return;
    }
    if (mode == 0 && tab == 3) {
        card(12, X, top, 97, "Sun & Sky", "Sky and lighting controls.", 12, false, true, true);
        endCard();
        card(13, R, top, 97, "Fog & Weather", "Fog and weather controls.", 12, false, true, true);
        endCard();
        float y = top + 110;
        card(14, X, y, 201, "Ped Changer", "Change local player model.", 12, true, false);
        label(X + 25, y + 124, "Model", "Select character model.");
        choose(201, X + 207, y + 127, 154, "Tung Tung Sahur|Ballerina Cappuccina|Tralalero Tralala");
        endCard();
        return;
    }
    if (mode == 0 && tab == 5) {
        card(15, X, top, 323, "HUD", "Heads-up display.", 13);
        label(X + 25, top + 124, "Radar", "Show radar overlay.");
        toggle(210, X + 331, top + 132, true);
        label(X + 25, top + 186, "Radar Range", "Radar display range.");
        rail(211, X + 207, top + 215, 154, .21f, 550, "m", 50);
        label(X + 25, top + 263, "World Radar", "Show radar in game world.");
        toggle(212, X + 331, top + 271);
        endCard();
        card(16, R, top, 323, "Features", "Miscellaneous features.", 4);
        label(R + 25, top + 124, "No Recoil", "Remove weapon recoil.");
        toggle(213, R + 331, top + 132);
        label(R + 25, top + 186, "Anti Flash", "Remove flashbang effects.");
        toggle(214, R + 331, top + 194);
        label(R + 25, top + 248, "Camera FOV", "Override camera FOV (0 = off).");
        rail(215, R + 207, top + 277, 154, 0, 120);
        endCard();
        return;
    }
    if (mode == 0 && tab == 2) {
        float limit = std::max(0.f, 955 - 256 * values[6021].k - 598);
        browse(idx, X, top, 803, 598, limit);
        float y = top - scroll[idx];
        clip(X, top, 790, 598);
        card(20, X, y, 97, "Player ESP", "Boxes, skeletons, bars and info.", 2, true, true, true);
        endCard();
        card(23, R, y, 97, "Chams", "Material overlays on players.", 2, true, false, true);
        endCard();
        y += 110;
        auto left = card(21, X, y, 355, "Tracers", "Bullet trail effects.", 2, true, false);
        auto slider = [&](int id, float x, float yy, S name, S hint, float val, float max, S unit = "",
                          float min = 0) {
            label(x + 25, yy, name, hint);
            rail(id, x + 207, yy + 29, 154, val, max, unit, min);
        };
        slider(220, X, y + 124, "Duration", "Tracer lifetime in ms.", .18f, 5000, "ms");
        slider(221, X, y + 201, "Width", "Trail thickness.", .25f, 60);
        slider(222, X, y + 278, "Glow", "Tracer glow intensity.", .46f, 22);
        endCard();
        auto right = card(24, R, y, 355, "OOF Arrows", "Off-screen player indicators.", 2, true, false);
        slider(223, R, y + 124, "Size", "Arrow size.", .14f, 50);
        slider(224, R, y + 201, "Radius", "Distance from center.", 0, 300, "", 30);
        label(R + 25, y + 278, "Style", "Arrow style.");
        choose(225, R + 207, y + 274, 154, "Triangle|Chevron|Circle");
        endCard();
        card(22, X, y + left + 13, 350, "Vehicles", "Vehicle ESP options.", 2);
        for (int j = 0; j < 4; j++) {
            float yy = y + left + 138 + j * 58;
            label(X + 25, yy, split("Enabled|Vehicle name|Distance|Occupants")[j], "Vehicle overlay.");
            toggle(226 + j, X + 331, yy + 9);
        }
        endCard();
        card(25, R, y + right + 13, 97, "Local Player", "Your own player ESP.", 2, false, true, true);
        endCard();
        pop();
        return;
    }
    if (mode == 0 && (tab == 1 || tab == 4))
        return;
    if (mode == 1 && tab == 1) {
        float limit = std::max({0.f, 352 - 333 * values[6030].k - 395 * values[6031].k,
                                140 - 242 * values[6032].k - 289 * values[6033].k});
        browse(idx, X, top, 803, 598, limit);
        float y = top - scroll[idx];
        clip(X, top, 790, 598);
        float a = card(30, X, y, 430, "Aim Assist", "Smooth humanized aim assistance for legit play.", 1,
                       true, true, true);
        label(X + 25, y + 124, "Hitboxes", "Hitboxes the assist may|target.");
        choose(301, X + 207, y + 126, 154, "Head|Chest|Left Arm|Right Arm|Left Leg|Right Leg|Pelvis", 1,
               true);
        label(X + 25, y + 201, "FOV", "Activation radius.");
        rail(302, X + 207, y + 231, 154, 1.f / 6, 30, " deg", 0, 1);
        label(X + 25, y + 278, "Speed", "Smoothing speed.");
        rail(303, X + 207, y + 308, 154, .1f, 300, "%");
        label(X + 25, y + 355, "Min Damage", "Minimum penetration|damage.");
        rail(304, X + 207, y + 385, 154, 0, 100, "", 0, 0, "Match Trigger");
        endCard();
        float t = y + a + 13;
        card(31, X, t, 493, "Triggerbot", "Fire automatically when the crosshair is on a target.", 0, true,
             false, true);
        label(X + 25, t + 124, "Trigger Hitbox", "Hitboxes that trigger a shot.");
        choose(305, X + 207, t + 126, 154, "Head|Chest|Left Arm|Right Arm|Left Leg|Right Leg|Pelvis", 127,
               true);
        label(X + 25, t + 201, "Hit Chance", "Required hit probability.");
        rail(306, X + 207, t + 231, 154, 0, 100, "%");
        label(X + 25, t + 278, "Trigger Min Damage", "Minimum damage to fire.");
        rail(307, X + 207, t + 308, 154, 0, 100, " dmg");
        label(X + 25, t + 355, "Reaction Time", "Delay before firing.");
        rail(308, X + 207, t + 385, 154, 0, 320, " ms", 0, 0, "Instant");
        label(X + 25, t + 432, "Smart Trigger", "Auto slow-walk on a target and fire once accurate.");
        toggle(309, X + 331, t + 440);
        endCard();
        a = card(32, R, y, 339, "Recoil Control System", "Pull the crosshair against recoil.", 1, true,
                 false);
        label(R + 25, y + 124, "RCS Speed", "Compensation speed.");
        rail(310, R + 207, y + 154, 154, .6f, 100, "%");
        label(R + 25, y + 201, "RCS Re-center", "Return the crosshair after spraying.");
        toggle(311, R + 331, y + 209, true);
        label(R + 25, y + 263, "RCS Start Bullet", "Shot index to begin|compensating.");
        rail(312, R + 207, y + 292, 154, .05f, 20, "", 1);
        endCard();
        t = y + a + 12;
        card(33, R, t, 386, "Other", "Auto revolver, backtrack and disablers.", 7);
        label(R + 25, t + 124, "Auto Revolver", "Keep the R8 Revolver cocked.");
        toggle(313, R + 331, t + 132);
        label(R + 25, t + 186, "Pro Spread", "Spread option.");
        toggle(314, R + 331, t + 194);
        label(R + 25, t + 248, "Backtrack", "Rewind enemy positions in time.");
        toggle(315, R + 331, t + 256);
        symbol(11, R + 306, t + 256, dim);
        if (click(R + 290, t + 243, 30, 26))
            options(34, R + 282, t + 266, "Backtrack");
        label(R + 25, t + 310, "Disablers", "Pause legit features in these|states.");
        choose(316, R + 207, t + 312, 154, "In Air|Flashed|In Smoke", 0, true);
        endCard();
        pop();
        return;
    }
    if ((mode == 1 && tab == 2) || (mode == 2 && tab == 1)) {
        for (int j = 0; j < 3; j++) {
            float x = X + 264 * j;
            float v = chase(anim[45 + j], sub == j, 22);
            box(x, top, 254, 36, mix(mix(canvas, panel, .6f), panel, v), 10);
            symbol(2, x + 22, top + 17, accent);
            txt(x + 39, top + 11, split("Enemy|Local|World")[j], 12, mix(dim, ink, v), 1);
            if (sub == j)
                icon(x + 230, top + 18, 0xf054, 10, ink);
            if (click(x, top, 254, 36)) {
                sub = j;
                pageStart = now;
            }
        }
        float y = top + 48;
        browse(idx, X, y, 803, 548, 109);
        clip(X, y, 790, 548);
        y -= scroll[idx];
        card(40 + sub * 6, X, y, 97, split("Player ESP|Local Player|World ESP")[sub],
             "Boxes, skeletons, bars and info on players.", 2, true, true, true);
        endCard();
        state(6041, 1);
        float a = card(41, X, y + 110, 217, "Offscreen Arrows",
                       "Arrows pointing at enemies outside the view.", 2, true, false);
        label(X + 25, y + 235, "Radius", "Distance from center.");
        rail(412, X + 207, y + 263, 154, .4f, 200);
        endCard();
        y += a + 123;
        card(42, X, y, 324, "Chams", "Custom materials on player models.", 2, true, false);
        label(X + 25, y + 124, "Material", "Shader material style.");
        swatch(418, X + 187, y + 141, rgb(0x9a32d1));
        choose(419, X + 207, y + 123, 154, "Shaded|Flat|Glow|Wireframe");
        label(X + 25, y + 201, "Hidden", "Draw player through walls.");
        toggle(413, X + 331, y + 209);
        swatch(414, X + 311, y + 209, rgb(0x5086ff));
        label(X + 25, y + 263, "Keybind", "Hotkey for Chams.");
        binding(415, X + 361, y + 271);
        endCard();
        preview(R, top + 48, 386, 537);
        pop();
        return;
    }
    if (mode == 1 && tab == 6) {

        card(64, X, top, 339, "Skins", "Player model and preview settings.", 6);
        label(X + 25, top + 124, "Model", "Choose a character.");
        choose(421, X + 207, top + 123, 154, "Agent|Agent / side|Agent / back");
        if (lastAngle != values[421].idx) {
            lastAngle = values[421].idx;
            yaw = lastAngle * 1.5707963f;
        }
        label(X + 25, top + 200, "Animation", "Rotate preview.");
        toggle(422, X + 331, top + 208);
        if (values[422].on)
            yaw = now;
        endCard();
        preview(R, top, 386, 584);
        return;
    }
    if (mode == 2 && tab == 6) {
        box(X, top, 786, 580, panel, 12);
        txt(X + 24, top + 20, "Scripts", 15, ink, 1);
        ImGui::SetCursorScreenPos({X + 24, top + 60});
        ImGui::InputTextMultiline("##notes", notes, sizeof notes, {737, 480},
                                  ImGuiInputTextFlags_AllowTabInput);
        return;
    }
    S label1 = split(mode == 1 ? "Rage|Legit|Visuals|Movement|Misc|Configs|Skins|Settings"
                               : "Combat|Visuals|World|Movement|Misc|Configs|Scripts|Settings")[tab];
    for (int j = 0; j < 2; j++) {
        float x = j ? R : X;
        int id = 70 + tab * 2 + j;
        card(id, x, top, 335, j ? "Options" : label1, j ? "Additional display options." : "Module settings.",
             j ? 7 : 1, true, false);
        label(x + 25, top + 124, j ? "Notifications" : "Enabled",
              j ? "Show status notifications." : "Enable this module.");
        toggle(9000 + id, x + 331, top + 132);
        label(x + 25, top + 186, j ? "Opacity" : "Strength", "Adjust the current value.");
        rail(9100 + id, x + 207, top + 216, 154, .5f, 100, "%");
        label(x + 25, top + 263, "Keybind", "Choose activation key.");
        binding(9200 + id, x + 361, top + 271);
        endCard();
    }
}
} // namespace studio
namespace studio {
void Screen::settings() {
    const float x = 264, width = 786;
    browse(7, 264, Top + 69, 803, 598, 40);
    clip(x, Top + 69, width, 598);
    float y = Top + 69 - scroll[7];
    box(x, y, width, 163, panel, 15);
    txt(x + 25, y + 25, "Overlay", 14.5f, ink, 1);
    for (int j = 0; j < 3; j++) {
        float yy = y + 72 + j * 33;
        txt(x + 25, yy - 6, split("Stream Proof|VSync|Watermark")[j], 12.8f, dim);
        txt(x + 200, yy - 5,
            split("Hide overlay from screen capture|Synchronize with display refresh rate|Show overlay "
                  "watermark")[j],
            11, subtle);
        toggle(500 + j, x + 731, yy, j == 2);
    }
    y += 176;
    box(x, y, width, 140, panel, 15);
    txt(x + 25, y + 25, "Session", 14.5f, ink, 1);
    auto &hold = state(503);
    if (hit(503, x + 560, y + 70, 200, 43))
        held = 503;
    hold.amount = held == 503 && hot(x + 560, y + 70, 200, 43) ? hold.amount + ImGui::GetIO().DeltaTime : 0;
    box(x + 560, y + 70, 200, 43, well, 18);
    box(x + 560, y + 70, 200 * sat(hold.amount / 1.5f), 43, fade(accent, .48f), 18);
    mid(x + 660, y + 91, "Hold to Uninject", 12.5f, ink, 1);
    if (hold.amount >= 1.5f) {
        held = -1;
        tell("Offline session reset");
        go(2);
    }
    y += 153;
    box(x, y, width, 121, panel, 15);
    txt(x + 25, y + 25, "Theme", 14.5f, ink, 1);
    for (int j = 0; j < 3; j++) {
        float u = x + 25 + j * 186;
        float v = chase(anim[90 + j], style == j, 22);
        if (button(380 + j, u, y + 65, 176, 37, split("Solid|Transparent|White")[j], mix(well, accent, v),
                   mix(well, accent, .25f + .75f * v), 18, 12.5f, ink))
            style = j;
    }
    y += 134;
    box(x, y, width, 88, panel, 15);
    txt(x + 25, y + 25, "Keybinds", 14.5f, ink, 1);
    txt(x + 25, y + 61, "Menu Toggle", 12.5f, dim);
    txt(x + 200, y + 63, "Key to open/close menu", 11, subtle);
    if (!values[504].init)
        state(504).key = "INS";
    binding(504, x + 760, y + 68);
    pop();
}
void Screen::preview(float x, float y, float width, float height) {
    box(x, y, width, height, panel, 14);
    symbol(2, x + 34, y + 35, accent);
    txt(x + 55, y + 27, "ESP Preview", 14.4f, ink, 1);
    txt(x + 25, y + 60, "Shows All Enemy ESP Functions", 12.5f, dim);
    txt(x + 25, y + 111, "Visible", 12.5f, dim);
    txt(x + width - 25, y + 111, "Behind Walls", 12.5f, accent, 0, 1);
    using namespace pose;
    const float cx = x + width / 2 + 1, cy = y + 332;
    auto &splitAt = state(434, .22f);
    const float oldU = x + 26 + anim[875] * (width - 52);
    if (click(oldU - 11, y + 126, 22, height - 182))
        held = 434;
    else if (click(cx - 80, cy - 112, 160, 224)) {
        held = 780;
        turnAt = ImGui::GetMousePos().x;
        turnStart = yaw;
    } else if (hit(434, x + 26, y + 128, width - 52, height - 184))
        held = 434;
    if (held == 780)
        yaw = turnStart + (ImGui::GetMousePos().x - turnAt) * .023f;
    if (held == 434) {
        splitAt.amount = sat((ImGui::GetMousePos().x - x - 26) / (width - 52));
        anim[875] = splitAt.amount;
    }
    const float u = x + 26 + chase(anim[875], splitAt.amount, 19) * (width - 52);
    const bool overlays = state(40, 1).on;
    const bool showBox = state(430, 1).on, showHP = state(431, 1).on, showBones = state(433, 1).on;
    for (int side = 0; side < 2; side++) {
        clip(side ? u : x, y, side ? x + width - u : u - x, height);
        art(8, cx - 72, cy - 114, 144, 228, 0, side ? rgb(0xe1e1e4) : white);
        if (overlays) {
            if (showBox)
                edge(cx - 37, cy - 92, 80, 184, side ? state(432, 0, rgb(0x57121c)).tint : rgb(0x5ca681), 0,
                     1.8f);
            if (showHP) {
                box(cx + 55, cy - 51, 5, 143, rgb(0x187619), 2);
                txt(cx + 64, cy - 93, "78hp", 12, rgb(0x236f31));
            }
            if (state(435).on)
                mid(cx, cy - 111, "oni", 12, ink);
            if (showBones) {
                C bones = state(4330, 0, white).tint;
                auto px = [&](Point p) { return cx + projectedX(p, yaw); };
                auto bone = [&](Point a, Point b) { line(px(a), cy + a.y, px(b), cy + b.y, bones, 1.4f); };
                auto &j = rig.joints;
                dl->AddCircle({px(j[0]), cy + j[0].y}, 9, bones, 32, 1.4f);
                for (int k = 0; k < 5; k++)
                    bone(j[k], j[k + 1]);
                for (int k : {6, 9, 12, 15}) {
                    bone(j[k < 12 ? 1 : 5], j[k]);
                    bone(j[k], j[k + 1]);
                    bone(j[k + 1], j[k + 2]);
                }
                bone(j[12], j[15]);
            }
        }
        pop();
    }
    line(u, y + 130, u, y + height - 74, ink, 2);
    box(u - 10, y + 126, 20, 20, white, 2);
}
void Screen::navCompact() {
    float x = 28, y = Top + 9;
    box(x, y, 1024, 662, canvas, 20);
    logo(x + 65, y + 21, .82f);
    auto names = split("Combat|Visuals|World|Movement|Misc|Configs|Scripts|Settings");
    for (int j = 0; j < 8; j++) {
        float yy = y + (j == 7 ? 560 : 54 + j * 42);
        float k = chase(anim[j], tab == j, 22);
        if (button(50 + j, x + 8, yy, 224, 38, "", mix(day ? rgb(0xdcdde3) : rgb(0x202127), panel, k), well,
                   11, 11))
            go(j);
        int ids[] = {0, 2, 12, 3, 4, 5, 6, 7};
        int first = dl->VtxBuffer.Size;
        symbol(ids[j], x + 29, yy + 19, mix(subtle, accent, k));
        for (int z = first; z < dl->VtxBuffer.Size; z++) {
            auto &p = dl->VtxBuffer[z].pos;
            p.x = x + 29 + (p.x - x - 29) * .72f;
            p.y = yy + 19 + (p.y - yy - 19) * .72f;
        }
        txt(x + 43, yy + 13, names[j], 11, mix(dim, ink, k));
        if (j == tab)
            icon(x + 210, yy + 19, 0xf054, 8, dim);
    }
    box(x + 8, y + 606, 224, 48, day ? well : rgb(0x202127), 10);
    avatar(x + 16, y + 614, 32);
    txt(x + 56, y + 618, "oni", 11, ink);
    txt(x + 57, y + 634, "Expires in: 27d 6h", 10, dim);
    box(x + 186, y + 614, 38, 19, fade(accent, .08f), 8);
    icon(x + 196, y + 623, 0xf521, 8, accent);
    txt(x + 205, y + 619, "Pro", 9, accent);
    if (click(x + 8, y + 606, 224, 48))
        change(0);
    box(x + 240, y + 8, 256, 38, day ? well : rgb(0x202127), 12);
    symbol(8, x + 261, y + 27, subtle);
    if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false))
        ImGui::SetKeyboardFocusHere();
    bool enter = input(810, x + 274, y + 8, 141, 38, search,
                       config() ? "Search configs..." : "Search modules...", 11, dim, accent);
    txt(x + 425, y + 22, "CTRL + F", 10, subtle);
    for (int j = 0; j < 4; j++)
        dl->AddCircle({x + 472 + 5 * (j % 2), y + 25 + 5 * (j / 2)}, 2, subtle, 12, 1);
    if (config() &&
        (button(850, x + 883, y + 8, 133, 38, "    Create Config", rgb(0xf5f5f5), white, 12, 11, black, 0) ||
         enter)) {
        snprintf(configName, sizeof configName, "%s", search);
        show(901, 8, 358, Top + 115, 365, 159);
    }
    if (config()) {
        edge(x + 908, y + 22, 9, 9, canvas, 3);
        line(x + 910, y + 26, x + 915, y + 26, canvas);
        line(x + 912, y + 24, x + 912, y + 29, canvas);
    }
}
void Screen::configs() {
    bool compact = mode == 2;
    int count = 0;
    for (auto &p : profiles)
        if (!p.removed && match(p.name + " " + p.author))
            count++;
    if (mode == 0 && !state(999).on) {
        txt(264, Top + 80, "No saved configs yet. Type a name in the search box and press Create Config.", 12,
            dim);
        return;
    }
    const float x = compact ? 268 : 264, y = Top + (compact ? 63 : 69), width = compact ? 760 : 786,
                h = compact ? 592 : 596;
    float limit = std::max(0.f, count * 134.f - h);
    if (hot(x, y, width, h) && !ImGui::GetIO().KeyCtrl)
        goal[29] -= ImGui::GetIO().MouseWheel * 83;
    goal[29] = std::clamp(goal[29], 0.f, limit);
    float sc = chase(scroll[29], goal[29], 20);
    float xx = x + width + 8, grip = h * h / (h + limit);
    if (compact && count == 5)
        grip = 464;
    if (click(xx, y, 10, h) && limit > 0)
        held = 790;
    if (held == 790 && limit > 0)
        goal[29] = limit * sat((ImGui::GetMousePos().y - y - grip / 2) / (h - grip));
    box(xx, y, 8, h, rgb(0x202127), 5);
    box(xx, y + (limit ? (h - grip) * sc / limit : 0), 8, grip, well, 5);
    clip(x, y, width, h);
    float cy = y - sc;
    for (int j = 0; j < int(profiles.size()); j++) {
        auto &p = profiles[j];
        if (p.removed || !match(p.name + " " + p.author))
            continue;
        auto &v = state(10000 + j, j == profile);
        v.on = j == profile;
        float k = chase(v.k, v.on, 20);
        float h = chase(v.hover, hot(x, cy, width, 126), 20);
        C title = mix(dim, ink, k + .32f * h), subtitle = mix(subtle, dim, k + .32f * h);
        box(x, cy, width, 126, mix(day ? rgb(0xdcdde3) : rgb(0x202127), panel, k + .36f * h), 12);
        if (click(x + 6, cy + 7, 27, 30))
            p.favorite = !p.favorite;
        if (p.favorite)
            icon(x + 22, cy + 23, 0xf005, 11, mix(subtle, rgb(0xffbf13), k));
        else {
            for (int z = 0; z < 11; z++) {
                float a = z * .6283185f - 1.5708f, r = z % 2 ? 3 : 5.7f;
                dl->PathLineTo({x + 22 + r * cosf(a), cy + 23 + r * sinf(a)});
            }
            dl->PathStroke(subtle, 0, 1);
        }
        txt(x + 36, cy + 16, p.name, 11.8f, title);
        txt(x + 16, cy + 39, p.description, 10.5f, subtitle);
        if (click(x + width - 48, cy + 6, 43, 32)) {
            loadProfile(j);
            tell(p.name);
        }
        box(x + width - 40, cy + 16, 24, 14, fade(mix(subtle, accent, k), .22f), 8);
        dot(x + width - 33 + 10 * k, cy + 23, 5, mix(subtle, accent, k));
        dot(x + width - 33 + 10 * k, cy + 23, 2, canvas);
        box(x + 8, cy + 92, 64, 26, fade(mix(subtle, accent, k), .085f), 8);
        icon(x + 22, cy + 105, 0xf2bd, 10, mix(subtle, accent, k));
        txt(x + 32, cy + 99, p.author, 10.5f, mix(dim, accent, k));
        if (button(881, x + width - 101, cy + 92, 25, 26, "", well, mix(well, accent, .09f), 7, 10) &&
            count > 1) {
            p.removed = true;
            if (j == profile)
                for (int z = 0; z < int(profiles.size()); z++)
                    if (!profiles[z].removed) {
                        profile = z;
                        break;
                    }
        }
        icon(x + width - 89, cy + 105, 0xf2ed, 10, subtle);
        if (button(882, x + width - 71, cy + 92, 63, 26, "", mix(well, ink, k), ink, 8, 10)) {
            copied = p.name;
            tell("Profile name copied locally");
        }
        icon(x + width - 57, cy + 105, 0xf1e0, 10, mix(subtle, black, k));
        txt(x + width - 46, cy + 99, "Share", 10.5f, mix(subtle, black, k));
        cy += 134;
    }
    pop();
}
} // namespace studio
namespace studio {
void Screen::options(int id, float x, float y, S label) {
    int height = id == 12 ? 330 : id == 13 ? 346 : id == 23 ? 250 : id == 34 ? 130 : 226;
    if (id == 12)
        x = 623;
    show(id, 3, x, y, 400, float(height), label);
}
void Screen::extra(int id, float x, float y, float width) {
    txt(x + 17, y + 18, popover.caption, 13, ink, 1);
    line(x + 17, y + 50, x + width - 17, y + 50, fade(dim, .12f));
    int base = 12000 + id * 20;
    auto row = [&](int i, float yy, S name, bool init = false) {
        txt(x + 17, y + yy - 7, name, 12.7f, ink, 1);
        toggle(base + i, x + 352, y + yy, init);
    };
    auto bar = [&](int i, float yy, S name, float init, float max, S unit = "") {
        txt(x + 17, y + yy - 30, name, 12.7f, ink, 1);
        rail(base + i, x + 17, y + yy, 365, init, max, unit);
    };
    if (id == 12) {
        row(0, 79, "Custom Sun");
        bar(1, 133, "Sun Brightness", .25f, 1000, "%");
        row(2, 169, "Remove Skybox");
        row(3, 208, "Custom Sky Color");
        txt(x + 17, y + 239, "Sky Color", 12.7f, ink, 1);
        swatch(base + 4, x + 373, y + 247, rgb(0x87a9d2));
        bar(5, 299, "Sky Glow", 0, 100);
    } else if (id == 13) {
        row(0, 79, "Remove Fog");
        row(1, 118, "Custom Fog");
        txt(x + 17, y + 150, "Fog Color", 12.7f, ink, 1);
        swatch(base + 2, x + 373, y + 157, rgb(0xb6b8bf));
        bar(3, 208, "Fog Density", .1f, 250);
        txt(x + 17, y + 231, "Fog Distance", 12.7f, ink, 1);
        rail(base + 4, x + 17, y + 261, 365, 0, 500, "m", 30);
        bar(5, 315, "Rain Intensity", 0, 100, "%");
    } else if (id == 23) {
        auto names = split("Flat|Textured|Glow|Chrome|Wireframe|Glass|Hologram|Galaxy|Marble");
        auto &v = state(base, 3);
        auto &more = state(base + 4);
        txt(x + 17, y + 77, "Style", 12.7f, ink, 1);
        if (button(861, x + 226, y + 66, 154, 35, "", well, mix(well, ink, .05f), 16, 12, ink))
            more.on = !more.on;
        txt(x + 239, y + 77, names[v.idx], 11.5f, ink);
        chevron(x + 361, y + 83, 1, dim);
        float expand = chase(more.k, more.on, 21);
        if (expand > .001f) {
            box(x + 16, y + 111, 364, 282 * expand, panel, 12);
            clip(x + 16, y + 111, 364, 282 * expand);
            for (int j = 0; j < 9; j++) {
                float yy = y + 115 + j * 30;
                if (hit(15000 + j, x + 21, yy, 353, 29)) {
                    v.idx = j;
                    more.on = false;
                }
                box(x + 21, yy, 353, 29,
                    j == v.idx ? fade(accent, .31f) : fade(well, values[15000 + j].hover), 9);
                txt(x + 31, yy + 8, names[j], 12, j == v.idx ? ink : dim);
            }
            pop();
        }
        float shift = 284 * expand;
        row(1, 127 + shift, "Tint", true);
        bar(2, 181 + shift, "Opacity", .6f, 100, "%");
        row(3, 219 + shift, "Material Chams");
    } else if (id == 34) {
        bar(1, 101, "Time", .45f, 200, " ms");
    } else if (id == 31) {
        row(0, 79, "Use Seed");
        row(1, 118, "Only in Scope");
        row(2, 157, "Through Walls");
        txt(x + 17, y + 189, "Keybind", 12.7f, ink, 1);
        binding(base + 3, x + 382, y + 196);
    } else if (id == 30 || id <= 11) {
        row(0, 79, "Only in Scope", id == 30);
        row(1, 118, "Human Moves");
        row(2, 157, "Through Walls");
        row(3, 196, "Draw FOV", true);
        swatch(base + 4, x + 332, y + 196, rgb(0xfc418c));
    } else {
        for (int i = 0; i < 4; i++) {
            int target = i == 0 ? 430 : i == 1 ? 431 : i == 2 ? 433 : 435;
            txt(x + 17, y + 72 + i * 39, split("Box|Health|Skeleton|Name")[i], 12.7f, ink, 1);
            toggle(target, x + 352, y + 79 + i * 39, i != 3);
        }
        swatch(432, x + 332, y + 79, rgb(0x57121c));
        swatch(4330, x + 332, y + 157, white);
    }
}
void Screen::floating() {
    if (last < 0)
        return;
    int id = last;
    auto [x, y, width, height, caption, list] = popover;
    if (id == 23) {
        height += 202 * values[12464].k;
        if (open < 0)
            values[12464].on = false;
    }
    float k = chase(opening, open >= 0, 27);
    if (k == 0 && open < 0) {
        last = -1;
        return;
    }
    allow = open >= 0 && opened < now;
    if (!hot(x, y, width, height) && click(0, 0, Stage, H)) {
        open = -1;
        allow = false;
        listen = -1;
    }
    int start = dl->VtxBuffer.Size;
    halo(x, y, width, height, 12, black, .3f, 19);
    box(x, y, width, height, kind < 2 ? panel : overlay, 12);
    edge(x, y, width, height, fade(dim, .09f), 12);
    clip(x, y, width, height);
    if (kind == 8) {
        txt(x + 20, y + 18, "Create Config", 15, ink, 1);
        box(x + 18, y + 47, width - 36, 40, well, 10);
        if (open == id && now == opened)
            ImGui::SetKeyboardFocusHere();
        bool enter = input(821, x + 31, y + 47, width - 61, 40, configName, "Config name", 13, dim, accent);
        if (button(822, x + 20, y + 102, 146, 38, "Cancel", well, panel, 12, 12, ink))
            open = -1;
        if ((button(823, x + 181, y + 102, 164, 38, "Create Config", accent, ink, 12, 12, canvas) || enter) &&
            configName[0]) {
            S name = configName;
            std::replace(name.begin(), name.end(), '|', ' ');
            profiles.push_back({name, "Saved local settings.", "oni"});
            profile = int(profiles.size() - 1);
            state(999).on = true;
            saveProfile();
            goal[29] = float(profiles.size() * 134);
            search[0] = configName[0] = 0;
            open = -1;
        }
    } else if (kind == 3)
        extra(id, x, y, width);
    else if (kind == 2)
        picker(id, x, y);
    else {
        auto &value = state(id);
        for (int j = 0; j < int(list.size()); j++) {
            float yy = y + 6 + j * 35;
            bool active = kind ? bool(value.idx & (1 << j)) : value.idx == j;
            if (hit(25000 + j, x + 5, yy, width - 10, 35)) {
                if (kind)
                    value.idx ^= 1 << j;
                else {
                    value.idx = j;
                    open = -1;
                    if (id == 900) {
                        int index = 0;
                        for (int z = 0; z < (int)profiles.size(); z++)
                            if (!profiles[z].removed && index++ == j) {
                                loadProfile(z);
                                break;
                            }
                    }
                }
            }
            float hoverK = values[25000 + j].hover;
            box(x + 5, yy, width - 10, 34, fade(well, hoverK), 8);
            txt(x + 39, yy + 11, list[j], 12.f, mix(dim, ink, active ? 1 : hoverK), 1);
            {
                box(x + 12, yy + 9, 17, 17, active ? accent : well, 5);
                if (active)
                    tick(x + 21, yy + 17, white);
            }
        }
    }
    pop();
    tint(start, k, 0, -6 * (1 - k));
}
void Screen::status() {
    float x = 30, y = 31, r = hud == 1 ? 404 : 414;
    if (hud != 2) {
        box(x, y, r, 51, overlay, 16);
        box(x + 7, y + 6, 127, 39, rgb(0x202127), 11);
        logo(x + 24, y + 21, .72f);
        box(x + 147, y + 16, 16, 18, rgb(0x45102b), 3);
        icon(x + 155, y + 25, 0xf0e7, 10);
        txt(x + 171, y + 19, hud ? "Blitzcc" : "getblitz.cc", 11, ink, 1);
        for (float t : {134.f, r - 171, r - 74})
            line(x + t, y + 17, x + t, y + 34, fade(dim, .32f));
        symbol(13, x + r - 151, y + 25, accent);
        txt(x + r - 132, y + 19, number((hud ? 223 : 427) + int(12 * cosf(now * 3))) + " fps", 11, ink);
        icon(x + r - 54, y + 25, 0xf0c2, 11, accent);
        txt(x + r - 41, y + 19, "0 ms", 11, ink);
    }
    if (!hud) {
        box(326, 773, 428, 49, overlay, 15);
        edge(326, 773, 428, 49, accent, 15, 2);
        box(340, 784, 111, 27, accent, 8);
        mid(395, 798, "ENTER  cancel", 13, canvas, 1);
        mid(601, 798, "Replaying  Connector  >  Underpass", 15, ink);
    }
    if (hud == 2) {
        x = W - 384;
        y = 10;
        box(x, y, 372, 215, overlay, 16);
        icon(x + 22, y + 20, 0xf1bc, 15, dim, true);
        txt(x + 37, y + 14, "Spotify Overlay", 12, ink, 1);
        line(x, y + 40, x + 372, y + 40, well);
        float ax = x + 14, ay = y + 55;
        grad(ax, ay, 61, 61, rgb(0x020912), rgb(0x7d867c), true, 10);
        box(ax + 2, ay + 21, 56, 15, rgb(0xe4ac17), 6);
        box(ax + 1, ay + 27, 54, 10, rgb(0xb17a13), 4);
        for (float u : {ax + 12, ax + 49}) {
            dot(u, ay + 34, 8, black);
            dot(u, ay + 34, 4, rgb(0x495157));
        }
        for (int i = 0; i < 2; ++i) {
            float xx = ax + 21 + i * 15;
            dot(xx, ay + 16, 3, rgb(0xc49277));
            box(xx - 5, ay + 19, 10, 14, i ? rgb(0x12202b) : rgb(0x72448e), 3);
            for (float side : {-1.f, 1.f})
                line(xx + side * 2, ay + 32, xx + side * 4, ay + 49 + i * 5, rgb(0x416683), 4);
        }
        mid(ax + 30, ay + 8, "Blue Line", 9, rgb(0x89b7b2), 1);
        txt(x + 88, y + 69, "Blue Line", 12, ink, 1);
        txt(x + 88, y + 87, "Code Engine", 11, dim);
        // Original sample text for the offline music widget.
        static constexpr float marks[] = {0,      1.3f,   4.36f,  7.88f,  11.28f, 14.6f,  17.55f, 20.86f,
                                          24.46f, 27.28f, 30.95f, 34.06f, 37.14f, 40.93f, 41.06f};
        static const char *lines[] = {
            "",
            "City lights on a train window",
            "A blue line moves through the night",
            "One more stop before the river",
            "Streetlights run across the glass",
            "The whole bridge turns silver",
            "A train on the other side",
            "Two windows meet for a moment",
            "The doors slide open",
            "A bicycle rolls down the platform",
            "The last bell fades",
            "A quiet street behind the station",
            "Morning finds the empty tracks",
            "The first train heads home"};
        float t = fmodf(compare ? referenceTime : now - musicStart, 41.06f);
        int index = 0;
        while (index < 13 && t >= marks[index + 1])
            index++;
        float progress = sat((t - marks[index]) / (marks[index + 1] - marks[index]));
        float yy = y + 127;
        clip(x + 12, y + 121, 348, 88);
        for (int j = index; j <= std::min(index + 3, 13); j++) {
            auto rows = split(lines[j]);
            float size = j == index ? 13.5f : 12.5f;
            if (!j)
                for (int z = 0; z < 3; z++)
                    dot(x + 20 + 14 * z, yy + 6 - sinf(t * 8 - z * 1.6f) * 3, 3.8f, white);
            float total = 0;
            for (auto &row : rows)
                total += fonts[0]->CalcTextSizeA(size * 1.12f, 1000, 0, row.c_str()).x;
            float filled = progress * total;
            for (auto &row : rows) {
                float extent = fonts[0]->CalcTextSizeA(size * 1.12f, 1000, 0, row.c_str()).x;
                float scale = extent > 340 ? 340 / extent : 1;
                C c = fade(dim, sat((y + 222 - yy) / 27) * .62f);
                txt(x + 14, yy, row, size * scale, c);
                if (index == j && filled > 0) {
                    clip(x + 14, yy - 3, std::min(340.f, filled * scale), 23);
                    txt(x + 14, yy, row, size * scale, ink);
                    pop();
                }
                filled -= extent;
                yy += 20;
            }
            yy += 9;
        }
        pop();
        for (int j = 0; j < 42; j++) {
            float ax = fmodf(j * 179.f + 14 * sinf(now + j) + 20, W),
                  ay = fmodf(j * 151.f + now * (15 + j % 19), H);
            if (ax < x || ay > y + 214)
                for (int spoke = 0; spoke < 3; spoke++) {
                    float angle = spoke * 1.0472f + now * .36f + j;
                    float u = (3 + j % 3) * cosf(angle), v = (3 + j % 3) * sinf(angle);
                    line(ax - u, ay - v, ax + u, ay + v, fade(white, .42f));
                }
        }
    }
}
void Screen::draw() {
    auto &io = ImGui::GetIO();
    now += io.DeltaTime;
    ImGui::SetNextWindowPos({0, 0});
    ImGui::SetNextWindowSize({float(Stage), float(H)});
    ImGui::Begin("##Blitz", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground |
                     ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoSavedSettings);
    dl = ImGui::GetWindowDrawList();
    drag = false;
    if (!ImGui::IsMouseDown(0)) {
        held = -1;
        part = 0;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_F6, false)) {
        hud = -1;
        change((mode + 1) % 3);
    }
    if (ImGui::IsKeyPressed(ImGuiKey_F8, false)) {
        hud = hud == 2 ? -1 : hud + 1;
        musicStart = now;
        open = last = -1;
        hidden = false;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && listen < 0) {
        if (open >= 0)
            open = -1;
        else if (hud >= 0)
            hud = -1;
        else if (*search)
            search[0] = 0;
        else
            close = true;
    }
    ImGuiKey key = ImGuiKey_Insert;
    if (values[504].init)
        for (int j = ImGuiKey_NamedKey_BEGIN; j < ImGuiKey_MouseLeft; ++j)
            if (values[504].key == ImGui::GetKeyName((ImGuiKey)j))
                key = (ImGuiKey)j;
    if (!io.WantTextInput && listen < 0 &&
        (ImGui::IsKeyPressed(key, false) || ImGui::IsKeyPressed(ImGuiKey_Insert, false)))
        hidden = !hidden;
    allow = open < 0 && !hidden;
    int old = actions;
    day = style == 2;
    ink = day ? rgb(0x24252b) : rgb(0xededf2);
    dim = day ? rgb(0x585965) : rgb(0xa6a6b0);
    inputInk = ink;
    panel = day ? white : rgb(0x24252c);
    well = day ? rgb(0xe3e4eb) : rgb(0x2b2c34);
    canvas = day ? rgb(0xe9ebf1) : rgb(0x17181d);
    overlay = day ? white : rgb(0x1d1e24);
    if (hud >= 0)
        status();
    else {
        int start = dl->VtxBuffer.Size;
        if (mode == 2)
            navCompact();
        else
            chrome();
        drag = actions == old && hot(0, Top, W, 59) && ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered();
        visited[mode] |= 1u << tab;
        int first = dl->VtxBuffer.Size;
        content();
        float k = transition();
        tint(first, k, 0, 5 * (1 - k));
        if (mode == 1) {
            if (compare) {
                cat.since = 0;
                cat.quote = 0;
            }
            cat.draw(*this, compare ? referenceTime : now);
        }
        if (open >= 0)
            popups |= 1u << kind;
        floating();
        if (feedback > now) {
            int u = dl->VtxBuffer.Size;
            box(380, H - 62, 320, 44, well, 11);
            mid(540, H - 40, message, 13, ink, 1);
            tint(u, sat((feedback - now) * 6));
        }
        float a = chase(fadeIn, !hidden, 24);
        tint(start, a * (style == 1 ? .84f : 1), 0, (1 - a) * 10);
    }
    ImGui::End();
}
} // namespace studio
