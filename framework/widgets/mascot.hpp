#pragma once
#include "draw.hpp"
namespace studio {
// All coordinates are local to the 425 x 236 illustration, before bobbing and head rotation.
struct Mascot {
    float sway = 0, look = 0, since = -1;
    int quote = 0;
    void draw(Surface &ui, float clock) {
        auto d = ui.dl;
        auto path = [&](V start, std::initializer_list<V> p, C c, C outline = 0, float thick = 3.f) {
            auto trace = [&]() {
                d->PathLineTo(start);
                auto it = p.begin();
                while (it != p.end()) {
                    V a = *it++;
                    V b = *it++;
                    V e = *it++;
                    d->PathBezierCubicCurveTo(a, b, e, 12);
                }
            };
            trace();
            d->PathFillConcave(c);
            if (outline) {
                trace();
                d->PathStroke(outline, ImDrawFlags_Closed, thick);
            }
        };
        auto ellipse = [&](float x, float y, float a, float b, C c, float r = 0) {
            d->AddEllipseFilled({x, y}, {a, b}, c, r, 40);
        };
        auto bez = [&](V a, V b, V c, V e, C col, float t = 2.5f) {
            d->AddBezierCubic(a, b, c, e, col, t, 14);
        };
        const C fur = rgb(0x92838b), milk = rgb(0xfff4ef), edge = rgb(0x453944), iris = rgb(0x332732),
                rose = rgb(0xf8adae);
        if (since < 0)
            since = clock;
        if (ui.click(279, 66, 201, 158)) {
            quote = (quote + 1) % 9;
            since = clock;
        }
        while (clock - since >= 30.f) {
            quote = (quote + 1) % 9;
            since += 30.f;
        }
        float elapsed = clock - since;
        auto m = ImGui::GetMousePos();
        float x = chase(look, ImGui::IsMousePosValid() ? std::clamp((m.x - 385) / 530, -1.f, 1.f) : 0.f, 8);
        float tilt = .024f * sinf(clock * 2.7f) + .048f * x;
        float lift = 1.6f * sinf(clock * 3.1f) + 5.f * expf(-4 * elapsed) * sinf(elapsed * 15);
        int first = d->VtxBuffer.Size;
        path({30, 90}, {{29, 41},   {56, 25},   {114, 25},  {179, 25},  {213, 44},  {218, 78},  {221, 101},
                        {205, 109}, {193, 121}, {185, 132}, {199, 152}, {208, 161}, {184, 159}, {172, 153},
                        {161, 143}, {138, 161}, {80, 162},  {55, 144},  {39, 132},  {29, 116},  {31, 91}},
             rgb(0xf9efea), edge, 4);
        const char *phrases[][2] = {
            {"Eco round?", "Steal a gun"},     {"Feed me", "frags"},       {"Nap after", "this match"},
            {"Check your", "corners!"},        {"Meow!", "Headshot time"}, {"Paws off", "my config"},
            {"Who needs", "a laser pointer?"}, {"Tuna for", "every ace"},  {"Rush B,", "no stopping"}};
        float size = quote == 6 ? 17.7f : 20.3f;
        auto width = [&](std::string_view s) {
            return ui.fonts[1]->CalcTextSizeA(size * 1.12f, 1000, 0, s.data(), s.data() + s.size()).x;
        };
        float start = 120 - std::max(width(phrases[quote][0]), width(phrases[quote][1])) * .5f;
        float erase = sat((elapsed - 28.68f) / .8f);
        for (int i = 0; i < 2; i++) {
            std::string_view s = phrases[quote][i];
            float local = elapsed - (i ? strlen(phrases[quote][0]) * .118f + .26f : 0);
            if (local < 0)
                continue;
            int count = std::min(int(s.size()), 1 + int(local / .118f));
            float xx = start, yy = 73 + 29 * i, cut = 29 + 183 * erase;
            for (int j = 0; j < count; j++) {
                float tx = start + width(s.substr(0, j));
                float a = 1 - .93f * smooth((cut - tx) / 18.f);
                auto glyph = s.substr(j, 1);
                ui.txt(tx, yy - size * .5f, glyph, size, fade(rgb(0x52474c), a), 1);
                xx = tx + width(glyph);
            }
            if (local < .118f * s.size() + (i ? .41f : .26f)) {
                float ly = yy + 1.6f * sinf(clock * 35);
                ui.line(xx + 1, ly - 3, xx + 11, ly + 11, fade(iris, .52f), 1.25f);
                ui.line(xx + 5, ly - 6, xx + 15, ly + 8, fade(iris, .52f), 1.25f);
            }
        }
        if (erase > 0 && erase < 1) {
            float ex = 26 + 154 * erase, ey = 52 + 2 * sinf(31 * clock),
                  alpha = std::min(sat(erase * 6), sat((1 - erase) * 7));
            ui.box(ex, ey, 35, 70, fade(edge, alpha), 6);
            ui.box(ex + 2, ey + 2, 31, 66, fade(rgb(0x4c4550), alpha), 5);
            ui.box(ex + 2, ey + 2, 31, 45, fade(rgb(0xc8996b), alpha), 4);
        }
        for (int j = 0; j < 2; j++) {
            float r = 4 + .75f * sinf(clock * 4);
            ui.line(50, 29, 39, 20, rose, r);
            ui.line(58, 24, 54, 11, rose, r);
        }
        ui.tint(first, 1, 76, -4 + lift * .5f);
        int head = d->VtxBuffer.Size;
        path({231, 180}, {{222, 162}, {207, 125}, {212, 118}, {217, 111}, {246, 118}, {259, 127}, {267, 121},
                          {282, 116}, {295, 115}, {297, 99},  {316, 73},  {327, 71},  {335, 68},  {351, 105},
                          {354, 126}, {373, 138}, {389, 170}, {377, 184}, {364, 202}, {348, 219}, {338, 224},
                          {308, 228}, {256, 223}, {237, 212}, {231, 202}, {229, 191}, {231, 181}},
             fur, edge, 4);
        path({214, 122},
             {{226, 122},
              {239, 133},
              {243, 138},
              {236, 143},
              {232, 157},
              {229, 171},
              {224, 156},
              {218, 137},
              {214, 123}},
             rgb(0xf2bcbb));
        path({311, 110},
             {{315, 98},
              {325, 76},
              {329, 76},
              {339, 81},
              {351, 113},
              {351, 122},
              {332, 108},
              {328, 108},
              {312, 110}},
             rgb(0xf4bfbd));
        path({260, 224}, {{284, 206}, {278, 178}, {302, 160}, {318, 151}, {340, 166}, {358, 182}, {351, 183},
                          {346, 181}, {344, 181}, {349, 188}, {353, 193}, {356, 196}, {351, 195}, {347, 193},
                          {344, 191}, {348, 204}, {342, 216}, {341, 225}, {303, 225}, {269, 224}, {261, 224}},
             milk);
        for (int j = 0; j < 4; j++)
            d->AddTriangleFilled({281.f, 184.f + j * 9}, {263.f + j, 202.f + j * 8}, {289.f, 194.f + j * 8},
                                 milk);
        for (int j = 0; j < 3; j++) {
            float cx = 265 + j * 14, cy = 129 - j * 6;
            path({cx, cy},
                 {{cx + 4, cy - 5},
                  {cx + 18, cy + 13},
                  {cx + 23, cy + 23},
                  {cx + 12, cy + 17},
                  {cx - 2, cy + 7},
                  {cx, cy + .2f}},
                 edge);
        }
        bez({235, 150}, {237, 140}, {246, 135}, {254, 137}, iris, 4);
        bez({311, 111}, {318, 104}, {332, 105}, {337, 111}, iris, 4);
        for (int i = 0; i < 2; i++) {
            float a = i ? 332 : 262, b = i ? 140 : 170;
            float blink = 1 - .96f * expf(-powf((fmodf(clock + 1, 5.25f) - 4.96f) / .075f, 2));
            ellipse(a, b, 25.5f, 23 * blink, edge, -.25f);
            ellipse(a, b, 22.4f, 20.2f * blink, milk, -.25f);
            ellipse(a - 1 + x * 2, b + 1, 11, 11 * blink, iris);
            ellipse(a + 2 + x * 2, b - 4 * blink, 3.2f, 3.2f * blink, white);
            for (int j = 0; j < 3; j++) {
                if (!i)
                    bez({252, 189.f + j * 6}, {240, 186.f + j * 6}, {225, 183.f + j * 6},
                        {211, 188.f + j * 9}, edge, 1.8f);
                else
                    bez({354, 155.f + j * 8}, {363, 147.f + j * 9}, {378, 140.f + j * 12},
                        {391, 141.f + j * 15}, edge, 1.8f);
            }
        }
        ellipse(312, 184, 6.1f, 9.5f, iris, -.45f);
        ellipse(312, 184, 4.1f, 7.5f, rose, -.4f);
        bez({294, 180}, {299, 189}, {311, 183}, {305, 170}, iris, 2.4f);
        bez({305, 171}, {308, 184}, {325, 175}, {320, 168}, iris, 2.4f);
        ellipse(304, 167, 8.5f, 3.2f, rose, -.42f);
        d->AddTriangleFilled({297, 169}, {311, 164}, {306, 174}, rose);
        ui.line(372, 110, 379, 97, rose, 5);
        ui.line(380, 119, 394, 114, rose, 5);
        for (int i = head; i < d->VtxBuffer.Size; i++) {
            auto &p = d->VtxBuffer[i].pos;
            float a = p.x - 300, b = p.y - 204;
            p = {376 + a * cosf(tilt) - b * sinf(tilt), 200 + lift + a * sinf(tilt) + b * cosf(tilt)};
        }
        ui.box(276, Top + 4, 200, 16, rgb(0x191a20));
        for (int j = 0; j < 2; j++) {
            float u = j ? 454 : 311, b = 211 - j * 4 + lift * .36f, r = j ? 30 : 26;
            ellipse(u, b, r + 2, 18, edge);
            ellipse(u, b - 2, r - 2, 14, fur);
            ellipse(u, b + 4, r, 15, edge);
            for (int k = 0; k < 3; k++) {
                float cx = u + (k - 1) * r * .58f, y = b + 4 + (k == 1 ? 1.5f : 0);
                ellipse(cx, y, r * .375f, 12, edge, (k - 1) * -.22f);
                ellipse(cx, y - 1, r * .32f, 10, milk, (k - 1) * -.22f);
            }
            ellipse(u, b - 2, r * .76f, 6, milk);
        }
    }
};
} // namespace studio
