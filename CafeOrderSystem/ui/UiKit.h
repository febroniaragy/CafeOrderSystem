#pragma once
// Small drawing helpers so the Windows Forms controls look like the styled design:
// espresso, copper and warm paper, shared by the cashier, admin and dialogs.
using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;

// ---------------------------------------------------------------------------------------------
// Theme: the only place that holds the colours of the program.
//
// The screens never type a colour themselves: they ask UiKit (UiKit::Card(), UiKit::Header(), ...)
// and UiKit asks Theme. Theme answers with the colour of the theme that is switched on, and it
// carries two complete palettes:
//
//   Normal     warm paper, espresso header, copper accent (the original look)
//   Christmas  deep red header with a band of Christmas pictures under the title row
//              (tree, Santa, snowman, gifts, a string of lights), warm red and gold on cream
//
// The button in the header of the cashier (and of the admin screen) flips the flag and repaints
// the open window in place, so the theme changes live and no window is reopened. See Toggle()
// and Repaint() at the bottom of this file.
// ---------------------------------------------------------------------------------------------
ref class Theme abstract sealed
{
public:
    // false = Normal palette, true = Christmas palette. The only piece of theme state.
    static bool Christmas = false;

    // ---- palette ----
    // Every colour returns the value of the theme that is on, so a screen built while the
    // Christmas theme is on is already Christmas.
    static Color Accent() { return Christmas ? Color::FromArgb(0x9B, 0x1C, 0x22) : Color::FromArgb(0x70, 0x51, 0x39); }
    static Color AccentDark() { return Christmas ? Color::FromArgb(0x82, 0x15, 0x1A) : Color::FromArgb(0x59, 0x40, 0x2E); }
    static Color AccentDarker() { return Christmas ? Color::FromArgb(0x68, 0x10, 0x14) : Color::FromArgb(0x45, 0x30, 0x25); }
    static Color PageBack() { return Christmas ? Color::FromArgb(0xF4, 0xEC, 0xE2) : Color::FromArgb(0xF1, 0xEC, 0xE6); }
    static Color Card() { return Christmas ? Color::FromArgb(0xFF, 0xFB, 0xF4) : Color::FromArgb(0xFF, 0xFC, 0xF8); }
    static Color Border() { return Christmas ? Color::FromArgb(0xE3, 0xD5, 0xC4) : Color::FromArgb(0xDD, 0xD2, 0xC7); }
    static Color Text() { return Christmas ? Color::FromArgb(0x2B, 0x1B, 0x18) : Color::FromArgb(0x2B, 0x21, 0x1D); }
    static Color Muted() { return Christmas ? Color::FromArgb(0x6E, 0x59, 0x51) : Color::FromArgb(0x6D, 0x5C, 0x52); }
    static Color FieldBack() { return Christmas ? Color::FromArgb(0xFA, 0xF2, 0xE8) : Color::FromArgb(0xF7, 0xF1, 0xEB); }
    static Color CellRule() { return Christmas ? Color::FromArgb(0xEE, 0xE2, 0xD5) : Color::FromArgb(0xEE, 0xE5, 0xDD); }
    static Color SoftFill() { return Christmas ? Color::FromArgb(0xF3, 0xE2, 0xD8) : Color::FromArgb(0xED, 0xE0, 0xD3); }
    static Color Danger() { return Christmas ? Color::FromArgb(0x8E, 0x2A, 0x22) : Color::FromArgb(0x96, 0x2E, 0x2C); }
    static Color DangerHover() { return Christmas ? Color::FromArgb(0x7E, 0x24, 0x1C) : Color::FromArgb(0x8E, 0x2B, 0x2A); }
    static Color DangerPress() { return Christmas ? Color::FromArgb(0x6F, 0x1F, 0x18) : Color::FromArgb(0x84, 0x28, 0x27); }
    static Color DangerFill() { return Christmas ? Color::FromArgb(0xF8, 0xEA, 0xE4) : Color::FromArgb(0xF8, 0xEB, 0xE7); }
    static Color DangerFillHover() { return Christmas ? Color::FromArgb(0xF2, 0xDC, 0xD4) : Color::FromArgb(0xF3, 0xDD, 0xD6); }
    static Color DangerFillPress() { return Christmas ? Color::FromArgb(0xE9, 0xCD, 0xC4) : Color::FromArgb(0xE8, 0xC9, 0xC0); }
    static Color Gold() { return Christmas ? Color::FromArgb(0xD9, 0xAB, 0x3F) : Color::FromArgb(0xE0, 0xAF, 0x87); }
    static Color GoldHover() { return Christmas ? Color::FromArgb(0xE8, 0xC1, 0x62) : Color::FromArgb(0xEC, 0xC4, 0xA4); }
    static Color GoldPress() { return Christmas ? Color::FromArgb(0xBE, 0x8E, 0x2C) : Color::FromArgb(0xCD, 0x98, 0x70); }
    static Color Sage() { return Christmas ? Color::FromArgb(0x2C, 0x6B, 0x45) : Color::FromArgb(0x2D, 0x62, 0x53); }
    static Color SageHover() { return Christmas ? Color::FromArgb(0x27, 0x5F, 0x3D) : Color::FromArgb(0x2B, 0x5D, 0x4F); }
    static Color SagePress() { return Christmas ? Color::FromArgb(0x22, 0x53, 0x35) : Color::FromArgb(0x27, 0x56, 0x49); }
    static Color OnHeader() { return Christmas ? Color::FromArgb(0xFF, 0xF4, 0xE4) : Color::FromArgb(0xFF, 0xF7, 0xEF); }
    static Color Header() { return Christmas ? Color::FromArgb(0x77, 0x1A, 0x1A) : Color::FromArgb(0x29, 0x1F, 0x1B); }
    static Color HeaderMuted() { return Christmas ? Color::FromArgb(0xE8, 0xC0, 0xB6) : Color::FromArgb(0xD2, 0xB9, 0xA8); }
    static Color DarkCard() { return Christmas ? Color::FromArgb(0x8E, 0x25, 0x25) : Color::FromArgb(0x32, 0x26, 0x22); }
    static Color DarkInset() { return Christmas ? Color::FromArgb(0x54, 0x10, 0x14) : Color::FromArgb(0x27, 0x1D, 0x19); }
    static Color DarkBorder() { return Christmas ? Color::FromArgb(0xA3, 0x3A, 0x3A) : Color::FromArgb(0x55, 0x42, 0x3A); }
    static Color DarkHover() { return Christmas ? Color::FromArgb(0x9E, 0x2D, 0x2D) : Color::FromArgb(0x4B, 0x38, 0x30); }
    static Color GoodFill() { return Christmas ? Color::FromArgb(0xE8, 0xF0, 0xE4) : Color::FromArgb(0xE5, 0xEE, 0xE8); }

    // The header is taller in the Christmas theme: the band under the title row is where the
    // tree, Santa, the snowman and the greeting are drawn. The gold line stays at the bottom.
    static int HeaderHeight() { return Christmas ? 138 : 94; }

    // ---- the Current order panel ----
    // The one coloured surface on the cashier screen: warm espresso and copper in the normal
    // theme, deep Christmas red in the Christmas theme. Everything else on the screen stays a
    // light card, so the order is the thing the eye lands on. These colours are part of the
    // palette list too, so the theme switch recolours the panel like every other control.
    static Color PanelBack() { return Christmas ? Color::FromArgb(0x6B, 0x14, 0x1A) : Color::FromArgb(0x4A, 0x35, 0x2B); }
    static Color PanelText() { return Christmas ? Color::FromArgb(0xFF, 0xF6, 0xEA) : Color::FromArgb(0xFF, 0xF3, 0xE6); }
    static Color PanelMuted() { return Christmas ? Color::FromArgb(0xEE, 0xC5, 0xBE) : Color::FromArgb(0xD6, 0xBB, 0xA9); }
    static Color PanelRule() { return Christmas ? Color::FromArgb(0x88, 0x2C, 0x2E) : Color::FromArgb(0x60, 0x48, 0x3A); }
    static Color PanelBorder() { return Christmas ? Color::FromArgb(0x9A, 0x38, 0x38) : Color::FromArgb(0x6E, 0x54, 0x44); }
    static Color PanelField() { return Christmas ? Color::FromArgb(0x86, 0x1F, 0x24) : Color::FromArgb(0x5E, 0x45, 0x38); }
    static Color PanelInset() { return Christmas ? Color::FromArgb(0x4E, 0x0E, 0x12) : Color::FromArgb(0x33, 0x23, 0x1C); }
    static Color PanelSelect() { return Christmas ? Color::FromArgb(0x97, 0x2A, 0x2C) : Color::FromArgb(0x77, 0x57, 0x42); }
    static Color PanelAccent() { return Christmas ? Color::FromArgb(0xEE, 0xCB, 0x74) : Color::FromArgb(0xE4, 0xB6, 0x8E); }

    // The label of the theme button: it names the theme that a click switches to.
    static String^ ToggleLabel()
    {
        String^ normal = L"Normal theme";
        String^ christmas = L"Christmas theme";
        return Christmas ? normal : christmas;
    }

    // The whole palette as a list, in a fixed order. Both themes answer with the same list of
    // colours, which is what lets Repaint() pair them up (see Toggle() below).
    static cli::array<Color>^ Palette(bool christmas)
    {
        bool keep = Christmas;
        Christmas = christmas;
        List<Color>^ list = gcnew List<Color>();
        list->Add(Accent());
        list->Add(AccentDark());
        list->Add(AccentDarker());
        list->Add(PageBack());
        list->Add(Card());
        list->Add(Border());
        list->Add(Text());
        list->Add(Muted());
        list->Add(FieldBack());
        list->Add(CellRule());
        list->Add(SoftFill());
        list->Add(Danger());
        list->Add(DangerHover());
        list->Add(DangerPress());
        list->Add(DangerFill());
        list->Add(DangerFillHover());
        list->Add(DangerFillPress());
        list->Add(Gold());
        list->Add(GoldHover());
        list->Add(GoldPress());
        list->Add(Sage());
        list->Add(SageHover());
        list->Add(SagePress());
        list->Add(OnHeader());
        list->Add(Header());
        list->Add(HeaderMuted());
        list->Add(DarkCard());
        list->Add(DarkInset());
        list->Add(DarkBorder());
        list->Add(DarkHover());
        list->Add(GoodFill());
        list->Add(PanelBack());
        list->Add(PanelText());
        list->Add(PanelMuted());
        list->Add(PanelRule());
        list->Add(PanelBorder());
        list->Add(PanelField());
        list->Add(PanelInset());
        list->Add(PanelSelect());
        list->Add(PanelAccent());
        Christmas = keep;
        return list->ToArray();
    }

    // One colour of the palette translated to the other palette. A colour that is not part of the
    // palette (a status colour, white, Color::Empty) is left exactly as it is.
    static Color Map(Color c, cli::array<Color>^ from, cli::array<Color>^ to)
    {
        int argb = c.ToArgb();
        for (int i = 0; i < from->Length && i < to->Length; ++i)
            if (from[i].ToArgb() == argb) return to[i];
        return c;
    }

    // Recolours a control and every control inside it, from the palette it was painted with to the
    // palette that is on now. Defined below RoundButton, because a button keeps its colours in its
    // own fields and they are recoloured too.
    static void Repaint(Control^ root, cli::array<Color>^ from, cli::array<Color>^ to);

    // Paints the window again in the palette that is on, if it is not the one it was built with.
    static void RepaintTo(Control^ root, bool paintedWith)
    {
        if (paintedWith == Christmas) return;
        Repaint(root, Palette(paintedWith), Palette(Christmas));
    }

    // The header button: flip the theme and repaint this window in place.
    static void Toggle(Control^ root)
    {
        bool was = Christmas;
        Christmas = !Christmas;
        Repaint(root, Palette(was), Palette(Christmas));
    }
};

// ---------------------------------------------------------------------------------------------
// ThemeArt: the Christmas pictures.
//
// Everything here is drawn with Graphics calls, so the pictures scale with the window and the
// project needs no image files. Only the Christmas theme calls into this class.
//
//   HeaderScene()  the whole header: a light fall of snow, the string of lights along the top
//                  edge, and the band under the title row (snow bank, tree, Santa, the snowman,
//                  a gift, and the greeting between them).
//   Tree / Santa / Snowman / Gift   one figure each, drawn inside the rectangle it is given.
//
// The colours below belong to the drawings, not to the palette, so they are not part of the
// switch in Theme::Palette(). Nothing outside the Christmas theme ever calls these.
// ---------------------------------------------------------------------------------------------
ref class ThemeArt abstract sealed
{
public:
    // ---- the header ----
    static void HeaderScene(Graphics^ g, int width, int height)
    {
        if (width < 40 || height < 40) return;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Snowfall(g, width, 16, height - 52);
        LightString(g, width, 4.0f);
        int bandHeight = height - 96;      // 94 px of title row, 2 px of gold line under the band
        if (bandHeight >= 32) Band(g, width, 94, bandHeight);
    }

    // A light fall of snow behind the title row.
    static void Snowfall(Graphics^ g, int width, int top, int bottom)
    {
        int span = bottom - top;
        if (span < 4) return;
        SolidBrush flake(Color::FromArgb(0x5C, 0xFF, 0xF6, 0xEC));
        for (int i = 0; i < 30; ++i) {
            float x = (float)((i * 173 + 29) % width);
            float y = (float)(top + ((i * 79 + 11) % span));
            float r = 1.0f + (float)(i % 3) * 0.8f;
            g->FillEllipse(% flake, x, y, r * 2.0f, r * 2.0f);
        }
    }

    // The string of lights: a wire that sags between hooks every 70 px, a bulb every 28 px.
    static void LightString(Graphics^ g, int width, float baseY)
    {
        const int step = 7;
        int n = width / step + 2;
        cli::array<PointF>^ pts = gcnew cli::array<PointF>(n);
        for (int i = 0; i < n; ++i) {
            float x = (float)(i * step);
            float y = baseY + 3.5f * (float)Math::Sin((double)x / 70.0 * Math::PI);
            pts[i] = PointF(x, y);
        }
        Pen wire(Color::FromArgb(0x4A, 0x0B, 0x0B), 1.3f);
        g->DrawLines(% wire, pts);
        for (int i = 0; i < n; i += 4)
            Bulb(g, pts[i].X, pts[i].Y + 3.0f, BulbColor(i / 4));
    }

    static Color BulbColor(int i)
    {
        switch (((i % 5) + 5) % 5) {
        case 0: return Color::FromArgb(0xE8, 0x3E, 0x3E);
        case 1: return Color::FromArgb(0xF4, 0xC6, 0x58);
        case 2: return Color::FromArgb(0x4E, 0xBA, 0x6C);
        case 3: return Color::FromArgb(0xF7, 0xF2, 0xE6);
        default: return Color::FromArgb(0x70, 0xAC, 0xEA);
        }
    }

    // One bulb: a soft glow, a dark cap on the wire, the glass, and a highlight.
    static void Bulb(Graphics^ g, float cx, float cy, Color c)
    {
        SolidBrush glow(Color::FromArgb(0x3A, c));
        g->FillEllipse(% glow, cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
        SolidBrush cap(Color::FromArgb(0x3C, 0x14, 0x14));
        g->FillRectangle(% cap, cx - 1.6f, cy - 4.6f, 3.2f, 2.0f);
        SolidBrush body(c);
        g->FillEllipse(% body, cx - 3.0f, cy - 4.0f, 6.0f, 8.5f);
        SolidBrush shine(Color::FromArgb(0x90, 0xFF, 0xFF, 0xFF));
        g->FillEllipse(% shine, cx - 1.5f, cy - 2.6f, 2.0f, 3.0f);
    }

    // The band under the title row: a deeper red shelf, a snow bank, the figures, the greeting.
    static void Band(Graphics^ g, int width, int top, int height)
    {
        Rectangle band(0, top, width, height);
        LinearGradientBrush back(band, Color::FromArgb(0x5A, 0x10, 0x12), Color::FromArgb(0x77, 0x1A, 0x1A), 90.0f);
        g->FillRectangle(% back, band);

        // ---- the snow bank along the bottom of the band ----
        float groundY = (float)(top + height - 6);
        int steps = Math::Max(3, width / 26 + 1);
        cli::array<PointF>^ bank = gcnew cli::array<PointF>(steps + 3);
        bank[0] = PointF(0.0f, (float)(top + height));
        for (int i = 0; i <= steps; ++i) {
            float x = (float)width * (float)i / (float)steps;
            float wave = 2.0f + 2.6f * (float)Math::Sin((double)x / 53.0);
            bank[i + 1] = PointF(x, groundY - wave);
        }
        bank[steps + 2] = PointF((float)width, (float)(top + height));
        SolidBrush snow(Color::FromArgb(0xF5, 0xFF, 0xFB, 0xF3));
        g->FillPolygon(% snow, bank);

        // ---- the figures and the greeting, centred in the band ----
        System::Drawing::Font^ font = gcnew System::Drawing::Font("Georgia", 13.5f, FontStyle::Italic);
        String^ words = L"Merry Christmas";
        SizeF size = g->MeasureString(words, font);
        float group = 32.0f + 8.0f + 28.0f + 14.0f + size.Width + 14.0f + 26.0f + 8.0f + 22.0f;
        float left = (float)((width - group) / 2.0);
        if (left < 14.0f) left = 14.0f;
        float feet = (float)(top + height - 6);
        Tree(g, left, feet - 36.0f, 32.0f, 36.0f);
        Santa(g, left + 40.0f, feet - 36.0f, 28.0f, 36.0f);
        float textX = left + 40.0f + 28.0f + 14.0f;
        float textY = (float)top + ((float)height - size.Height) / 2.0f - 1.0f;
        SolidBrush shade(Color::FromArgb(0x70, 0x38, 0x08, 0x08));
        g->DrawString(words, font, % shade, PointF(textX + 1.0f, textY + 1.0f));
        SolidBrush gold(Color::FromArgb(0xF4, 0xEC, 0xCB, 0x8A));
        g->DrawString(words, font, % gold, PointF(textX, textY));
        float snowX = textX + size.Width + 14.0f;
        Snowman(g, snowX, feet - 36.0f, 26.0f, 36.0f);
        Gift(g, snowX + 34.0f, feet - 20.0f, 22.0f, 20.0f);
        delete font;
    }

    // ---- the figures ----
    // A tree in (x, y, w, h): three green tiers, a gold star, coloured baubles.
    static void Tree(Graphics^ g, float x, float y, float w, float h)
    {
        SolidBrush trunk(Color::FromArgb(0x6E, 0x46, 0x2C));
        g->FillRectangle(% trunk, x + w * 0.42f, y + h * 0.78f, w * 0.16f, h * 0.22f);
        SolidBrush dark(Color::FromArgb(0x1B, 0x59, 0x34));
        SolidBrush light(Color::FromArgb(0x2D, 0x7B, 0x4A));
        cli::array<PointF>^ tier = gcnew cli::array<PointF>(3);
        for (int i = 0; i < 3; ++i) {
            float apex = y + h * (0.02f + 0.21f * (float)i);
            float base = y + h * (0.42f + 0.20f * (float)i);
            float half = w * (0.27f + 0.12f * (float)i);
            tier[0] = PointF(x + w * 0.5f, apex);
            tier[1] = PointF(x + w * 0.5f + half, base);
            tier[2] = PointF(x + w * 0.5f - half, base);
            if (i % 2 == 0) g->FillPolygon(% dark, tier);
            else g->FillPolygon(% light, tier);
        }
        SolidBrush gold(Color::FromArgb(0xF8, 0xDD, 0x76));
        g->FillEllipse(% gold, x + w * 0.5f - 2.6f, y, 5.2f, 5.2f);
        SolidBrush red(Color::FromArgb(0xEA, 0x55, 0x46));
        g->FillEllipse(% red, x + w * 0.30f, y + h * 0.52f, 3.4f, 3.4f);
        g->FillEllipse(% red, x + w * 0.62f, y + h * 0.70f, 3.4f, 3.4f);
        SolidBrush blue(Color::FromArgb(0x76, 0xB6, 0xE8));
        g->FillEllipse(% blue, x + w * 0.58f, y + h * 0.38f, 3.2f, 3.2f);
        g->FillEllipse(% blue, x + w * 0.34f, y + h * 0.74f, 3.2f, 3.2f);
    }

    // Santa in (x, y, w, h): red coat, gold buckle, white beard, red hat with a white pompom.
    static void Santa(Graphics^ g, float x, float y, float w, float h)
    {
        SolidBrush coat(Color::FromArgb(0xC2, 0x24, 0x24));
        g->FillEllipse(% coat, x + w * 0.12f, y + h * 0.62f, w * 0.76f, h * 0.38f);
        SolidBrush belt(Color::FromArgb(0x3A, 0x26, 0x20));
        g->FillRectangle(% belt, x + w * 0.16f, y + h * 0.78f, w * 0.68f, h * 0.10f);
        SolidBrush buckle(Color::FromArgb(0xE8, 0xC6, 0x6A));
        g->FillRectangle(% buckle, x + w * 0.42f, y + h * 0.76f, w * 0.16f, h * 0.14f);
        SolidBrush boot(Color::FromArgb(0x2E, 0x1C, 0x18));
        g->FillEllipse(% boot, x + w * 0.20f, y + h * 0.92f, w * 0.26f, h * 0.10f);
        g->FillEllipse(% boot, x + w * 0.54f, y + h * 0.92f, w * 0.26f, h * 0.10f);
        SolidBrush skin(Color::FromArgb(0xF7, 0xCB, 0xA6));
        g->FillEllipse(% skin, x + w * 0.23f, y + h * 0.26f, w * 0.54f, h * 0.36f);
        SolidBrush white(Color::FromArgb(0xFF, 0xFB, 0xF4));
        g->FillEllipse(% white, x + w * 0.19f, y + h * 0.38f, w * 0.62f, h * 0.42f);
        SolidBrush eye(Color::FromArgb(0x33, 0x22, 0x1E));
        g->FillEllipse(% eye, x + w * 0.38f, y + h * 0.38f, 2.2f, 2.2f);
        g->FillEllipse(% eye, x + w * 0.56f, y + h * 0.38f, 2.2f, 2.2f);
        SolidBrush nose(Color::FromArgb(0xE0, 0x9A, 0x7C));
        g->FillEllipse(% nose, x + w * 0.46f, y + h * 0.44f, 2.6f, 2.4f);
        SolidBrush brim(Color::FromArgb(0xFF, 0xFB, 0xF4));
        g->FillRectangle(% brim, x + w * 0.15f, y + h * 0.22f, w * 0.70f, h * 0.11f);
        cli::array<PointF>^ hat = gcnew cli::array<PointF>(3);
        hat[0] = PointF(x + w * 0.17f, y + h * 0.23f);
        hat[1] = PointF(x + w * 0.83f, y + h * 0.23f);
        hat[2] = PointF(x + w * 0.74f, y + h * 0.04f);
        g->FillPolygon(% coat, hat);
        g->FillEllipse(% white, x + w * 0.66f, y, w * 0.20f, h * 0.14f);
    }

    // A snowman in (x, y, w, h): three snowballs, a scarf, a carrot, a top hat.
    static void Snowman(Graphics^ g, float x, float y, float w, float h)
    {
        SolidBrush body(Color::FromArgb(0xFF, 0xFD, 0xF8));
        Pen edge(Color::FromArgb(0x9C, 0xB6, 0xC8), 0.9f);
        g->FillEllipse(% body, x + w * 0.08f, y + h * 0.50f, w * 0.84f, h * 0.50f);
        g->DrawEllipse(% edge, x + w * 0.08f, y + h * 0.50f, w * 0.84f, h * 0.50f);
        g->FillEllipse(% body, x + w * 0.21f, y + h * 0.24f, w * 0.58f, h * 0.34f);
        g->DrawEllipse(% edge, x + w * 0.21f, y + h * 0.24f, w * 0.58f, h * 0.34f);
        g->FillEllipse(% body, x + w * 0.31f, y + h * 0.03f, w * 0.38f, h * 0.26f);
        g->DrawEllipse(% edge, x + w * 0.31f, y + h * 0.03f, w * 0.38f, h * 0.26f);
        // arms
        Pen arm(Color::FromArgb(0x6E, 0x46, 0x2C), 1.3f);
        g->DrawLine(% arm, x + w * 0.21f, y + h * 0.38f, x + w * 0.02f, y + h * 0.24f);
        g->DrawLine(% arm, x + w * 0.79f, y + h * 0.38f, x + w * 0.98f, y + h * 0.24f);
        // scarf
        SolidBrush scarf(Color::FromArgb(0xC2, 0x24, 0x24));
        g->FillRectangle(% scarf, x + w * 0.28f, y + h * 0.27f, w * 0.44f, h * 0.07f);
        g->FillRectangle(% scarf, x + w * 0.62f, y + h * 0.33f, w * 0.11f, h * 0.16f);
        // face
        SolidBrush eye(Color::FromArgb(0x3A, 0x2A, 0x26));
        g->FillEllipse(% eye, x + w * 0.41f, y + h * 0.12f, 1.9f, 1.9f);
        g->FillEllipse(% eye, x + w * 0.55f, y + h * 0.12f, 1.9f, 1.9f);
        SolidBrush carrot(Color::FromArgb(0xE8, 0x8A, 0x2A));
        cli::array<PointF>^ nose = gcnew cli::array<PointF>(3);
        nose[0] = PointF(x + w * 0.50f, y + h * 0.17f);
        nose[1] = PointF(x + w * 0.72f, y + h * 0.20f);
        nose[2] = PointF(x + w * 0.50f, y + h * 0.23f);
        g->FillPolygon(% carrot, nose);
        // buttons
        g->FillEllipse(% eye, x + w * 0.47f, y + h * 0.34f, 2.0f, 2.0f);
        g->FillEllipse(% eye, x + w * 0.47f, y + h * 0.42f, 2.0f, 2.0f);
        g->FillEllipse(% eye, x + w * 0.47f, y + h * 0.62f, 2.2f, 2.2f);
        g->FillEllipse(% eye, x + w * 0.47f, y + h * 0.74f, 2.2f, 2.2f);
        // top hat
        SolidBrush hat(Color::FromArgb(0x2A, 0x1E, 0x1C));
        g->FillRectangle(% hat, x + w * 0.30f, y - h * 0.04f, w * 0.40f, h * 0.05f);
        g->FillRectangle(% hat, x + w * 0.38f, y - h * 0.15f, w * 0.24f, h * 0.12f);
        SolidBrush band(Color::FromArgb(0xC2, 0x24, 0x24));
        g->FillRectangle(% band, x + w * 0.38f, y - h * 0.06f, w * 0.24f, h * 0.03f);
    }

    // A wrapped gift in (x, y, w, h): red box, gold ribbon and a bow.
    static void Gift(Graphics^ g, float x, float y, float w, float h)
    {
        SolidBrush box(Color::FromArgb(0xC2, 0x24, 0x24));
        g->FillRectangle(% box, x, y + h * 0.34f, w, h * 0.66f);
        SolidBrush lid(Color::FromArgb(0xD9, 0x3A, 0x32));
        g->FillRectangle(% lid, x - 1.0f, y + h * 0.22f, w + 2.0f, h * 0.16f);
        SolidBrush ribbon(Color::FromArgb(0xE8, 0xC6, 0x6A));
        g->FillRectangle(% ribbon, x + w * 0.40f, y + h * 0.22f, w * 0.20f, h * 0.78f);
        g->FillRectangle(% ribbon, x - 1.0f, y + h * 0.55f, w + 2.0f, h * 0.14f);
        g->FillEllipse(% ribbon, x + w * 0.20f, y + h * 0.02f, w * 0.30f, h * 0.24f);
        g->FillEllipse(% ribbon, x + w * 0.50f, y + h * 0.02f, w * 0.30f, h * 0.24f);
    }
};

// The dark header of the screens. It paints itself, so in the Christmas theme the lights, the
// snow and the band of pictures are part of the header itself: nothing extra to show or hide, and
// the switch that flips the palette flips the pictures with it. In the normal theme it is the
// plain dark strip the screens always had.
ref class ChristmasHeader : public Panel
{
public:
    ChristmasHeader()
    {
        SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint |
            ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);
    }

protected:
    virtual void OnPaint(PaintEventArgs^ e) override
    {
        Graphics^ g = e->Graphics;
        g->Clear(BackColor);
        if (!Theme::Christmas) return;
        ThemeArt::HeaderScene(g, Width, Height);
    }
};

// ---------------------------------------------------------------------------------------------
// UiKit: the names the screens use. Each one asks Theme for the colour of the current theme.
// ---------------------------------------------------------------------------------------------
ref class UiKit abstract sealed
{
public:
    static Color Accent() { return Theme::Accent(); }
    static Color AccentDark() { return Theme::AccentDark(); }
    static Color AccentDarker() { return Theme::AccentDarker(); }
    static Color PageBack() { return Theme::PageBack(); }
    static Color Card() { return Theme::Card(); }
    static Color Border() { return Theme::Border(); }
    static Color Text() { return Theme::Text(); }
    static Color Muted() { return Theme::Muted(); }
    static Color Danger() { return Theme::Danger(); }
    static Color Gold() { return Theme::Gold(); }
    static Color Sage() { return Theme::Sage(); }
    static Color SoftFill() { return Theme::SoftFill(); }
    static Color OnHeader() { return Theme::OnHeader(); }
    static Color Header() { return Theme::Header(); }
    static Color HeaderMuted() { return Theme::HeaderMuted(); }
    static Color DarkCard() { return Theme::DarkCard(); }
    static Color DarkInset() { return Theme::DarkInset(); }
    static Color DarkBorder() { return Theme::DarkBorder(); }
    static Color DarkHover() { return Theme::DarkHover(); }
    static Color FieldBack() { return Theme::FieldBack(); }
    static Color CellRule() { return Theme::CellRule(); }
    static Color GoodFill() { return Theme::GoodFill(); }
    static Color DangerFill() { return Theme::DangerFill(); }
    static Color PanelBack() { return Theme::PanelBack(); }
    static Color PanelText() { return Theme::PanelText(); }
    static Color PanelMuted() { return Theme::PanelMuted(); }
    static Color PanelRule() { return Theme::PanelRule(); }
    static Color PanelBorder() { return Theme::PanelBorder(); }
    static Color PanelField() { return Theme::PanelField(); }
    static Color PanelInset() { return Theme::PanelInset(); }
    static Color PanelSelect() { return Theme::PanelSelect(); }
    static Color PanelAccent() { return Theme::PanelAccent(); }

    static GraphicsPath^ RoundRect(RectangleF r, float radius)
    {
        float d = radius * 2.0f;
        GraphicsPath^ p = gcnew GraphicsPath();
        p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
        p->AddArc(r.X + r.Width - d, r.Y, d, d, 270.0f, 90.0f);
        p->AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0.0f, 90.0f);
        p->AddArc(r.X, r.Y + r.Height - d, d, d, 90.0f, 90.0f);
        p->CloseFigure();
        return p;
    }

    static System::Drawing::Font^ Font(float size, bool bold)
    {
        return gcnew System::Drawing::Font("Segoe UI", size, bold ? FontStyle::Bold : FontStyle::Regular);
    }

    static System::Drawing::Font^ Display(float size)
    {
        return gcnew System::Drawing::Font("Georgia", size, FontStyle::Regular);
    }

    static Label^ MakeLabel(String^ text, int x, int y, int w, int h, float size, bool bold, Color fore, Color back)
    {
        Label^ l = gcnew Label();
        l->Text = text;
        l->Location = Point(x, y);
        l->Size = System::Drawing::Size(w, h);
        l->Font = Font(size, bold);
        l->ForeColor = fore;
        l->BackColor = back;
        return l;
    }
};

// A card with rounded corners and a thin border.
ref class RoundedPanel : public Panel
{
public:
    RoundedPanel()
    {
        SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint |
            ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);
        BackColor = UiKit::Card();
    }

protected:
    virtual void OnPaint(PaintEventArgs^ e) override
    {
        Graphics^ g = e->Graphics;
        g->Clear(Parent != nullptr ? Parent->BackColor : UiKit::PageBack());
        g->SmoothingMode = SmoothingMode::AntiAlias;
        if (Width < 3 || Height < 3) return;
        float radius = Math::Min(12.0f, (Math::Min(Width, Height) - 2) / 2.0f);
        GraphicsPath^ path = UiKit::RoundRect(RectangleF(0.5f, 0.5f, Width - 1.5f, Height - 1.5f), radius);
        SolidBrush fill(BackColor);
        Color edge = UiKit::Border();
        if (BackColor == UiKit::DarkCard()) edge = UiKit::DarkBorder();
        else if (BackColor == UiKit::PanelBack()) edge = UiKit::PanelBorder();
        Pen pen(edge);
        g->FillPath(% fill, path);
        g->DrawPath(% pen, path);
        delete path;
    }
};

// A rounded button. Static = true suppresses hover feedback on the order badge.
ref class RoundButton : public Button
{
public:
    Color Fill;
    Color HoverFill;
    Color PressFill;
    Color TextColor;
    Color OutlineColor;   // Color::Empty = no outline
    bool  Static;

    RoundButton()
    {
        SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint |
            ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);
        FlatStyle = System::Windows::Forms::FlatStyle::Flat;
        FlatAppearance->BorderSize = 0;
        Font = UiKit::Font(10.0f, true);
        Fill = UiKit::Accent();
        HoverFill = UiKit::AccentDark();
        PressFill = UiKit::AccentDarker();
        TextColor = Color::White;
        OutlineColor = Color::Empty;
        Static = false;
        hover_ = false;
        down_ = false;
        Cursor = Cursors::Hand;
    }

    // Colors in one call.
    void Style(Color fill, Color hover, Color press, Color text, Color outline)
    {
        Fill = fill; HoverFill = hover; PressFill = press; TextColor = text; OutlineColor = outline;
        Invalidate();
    }

protected:
    virtual void OnMouseEnter(EventArgs^ e) override { hover_ = true; Invalidate(); Button::OnMouseEnter(e); }
    virtual void OnMouseLeave(EventArgs^ e) override { hover_ = false; down_ = false; Invalidate(); Button::OnMouseLeave(e); }
    virtual void OnMouseDown(MouseEventArgs^ e) override { down_ = true; Invalidate(); Button::OnMouseDown(e); }
    virtual void OnMouseUp(MouseEventArgs^ e) override { down_ = false; Invalidate(); Button::OnMouseUp(e); }

    virtual void OnPaint(PaintEventArgs^ e) override
    {
        Graphics^ g = e->Graphics;
        g->Clear(Parent != nullptr ? Parent->BackColor : UiKit::PageBack());
        g->SmoothingMode = SmoothingMode::AntiAlias;
        if (Width < 3 || Height < 3) return;

        Color c = Fill;
        if (!Static) {
            if (down_) c = PressFill;
            else if (hover_) c = HoverFill;
        }
        float radius = Math::Min(8.0f, (Math::Min(Width, Height) - 2) / 2.0f);
        GraphicsPath^ path = UiKit::RoundRect(RectangleF(0.5f, 0.5f, Width - 1.5f, Height - 1.5f), radius);
        SolidBrush fill(c);
        g->FillPath(% fill, path);
        if (OutlineColor != Color::Empty) {
            Pen pen(OutlineColor);
            g->DrawPath(% pen, path);
        }
        delete path;
        int inset = Math::Min(5, (Width - 1) / 2);
        TextRenderer::DrawText(g, Text, Font, System::Drawing::Rectangle(inset, 0, Width - inset * 2, Height), TextColor,
            TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine |
            TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        if (!Static && Focused && ShowFocusCues && Width > 10 && Height > 10)
            ControlPaint::DrawFocusRectangle(g, System::Drawing::Rectangle(4, 4, Width - 8, Height - 8), TextColor, c);
    }

private:
    bool hover_;
    bool down_;
};

// The live theme switch. A form keeps its colours in the controls themselves, so switching the
// palette is not enough: this walks the window, and for every control asks Theme::Map() which
// colour of the old palette it is holding and puts the matching colour of the new palette in its
// place. Buttons hold five colours of their own, so those are translated too. Nothing else about
// the control changes, which is why the switch keeps every piece of state on the screen.
void Theme::Repaint(Control^ root, cli::array<Color>^ from, cli::array<Color>^ to)
{
    if (root == nullptr) return;

    RoundButton^ button = dynamic_cast<RoundButton^>(root);
    if (button != nullptr) {
        button->Fill = Map(button->Fill, from, to);
        button->HoverFill = Map(button->HoverFill, from, to);
        button->PressFill = Map(button->PressFill, from, to);
        button->TextColor = Map(button->TextColor, from, to);
        button->OutlineColor = Map(button->OutlineColor, from, to);
    }
    root->BackColor = Map(root->BackColor, from, to);
    root->ForeColor = Map(root->ForeColor, from, to);

    for each(Control ^ child in root->Controls)
        Repaint(child, from, to);
    root->Invalidate(true);
}

// Ready made button styles used on the screens.
ref class Buttons abstract sealed
{
public:
    static RoundButton^ Make(String^ text, int x, int y, int w, int h)
    {
        RoundButton^ b = gcnew RoundButton();
        b->Text = text;
        b->Location = Point(x, y);
        b->Size = System::Drawing::Size(w, h);
        return b;
    }
    static void OnPanel(RoundButton^ b)   // quiet button on the coloured order panel
    {
        b->Style(UiKit::PanelField(), UiKit::PanelSelect(), UiKit::PanelInset(), UiKit::PanelText(), UiKit::PanelRule());
    }
    static void QuietDangerOnPanel(RoundButton^ b)   // Remove line, on the coloured order panel
    {
        b->Style(UiKit::PanelField(), UiKit::PanelSelect(), UiKit::PanelInset(), Color::FromArgb(0xF4, 0xAE, 0x9E), UiKit::PanelRule());
    }
    static void Primary(RoundButton^ b) {}
    static void Outlined(RoundButton^ b)   // quiet button on a card
    {
        b->Style(UiKit::Card(), UiKit::SoftFill(), UiKit::Border(), UiKit::Text(), UiKit::Border());
    }
    static void OnHeader(RoundButton^ b)   // cream button on the dark header
    {
        b->Style(UiKit::DarkCard(), UiKit::DarkHover(), UiKit::DarkInset(), UiKit::OnHeader(), UiKit::DarkBorder());
    }
    static void ThemeToggle(RoundButton^ b)   // the theme switch on the header
    {
        b->Style(UiKit::DarkCard(), UiKit::DarkHover(), UiKit::DarkInset(), UiKit::Gold(), UiKit::DarkBorder());
    }
    static void Copper(RoundButton^ b)
    {
        b->Style(UiKit::Gold(), Theme::GoldHover(), Theme::GoldPress(), UiKit::Header(), Color::Empty);
    }
    static void QuietDanger(RoundButton^ b)
    {
        b->Style(UiKit::DangerFill(), Theme::DangerFillHover(), Theme::DangerFillPress(), UiKit::Danger(), UiKit::Border());
    }
    static void Danger(RoundButton^ b)
    {
        b->Style(UiKit::Danger(), Theme::DangerHover(), Theme::DangerPress(), Color::White, Color::Empty);
    }
    static void Sage(RoundButton^ b)   // the confirmed order button
    {
        b->Style(UiKit::Sage(), Theme::SageHover(), Theme::SagePress(), Color::White, Color::Empty);
    }
    static void Colored(RoundButton^ b, int r, int g, int bl)
    {
        Color c = Color::FromArgb(r, g, bl);
        b->Style(c, ControlPaint::Dark(c, 0.05f), ControlPaint::Dark(c, 0.12f), Color::White, Color::Empty);
    }
};

// Layout helpers: cards are built from TableLayoutPanels so everything stretches with the window
// (no fixed pixel positions inside a card).
ref class Lay abstract sealed
{
public:
    static TableLayoutPanel^ Grid(Color back)
    {
        TableLayoutPanel^ t = gcnew TableLayoutPanel();
        t->Dock = DockStyle::Fill;
        t->BackColor = back;
        t->Margin = System::Windows::Forms::Padding(0);
        return t;
    }
    // Adds a row (or column) style. Percent = share of the free space, otherwise a fixed size in pixels.
    static void Row(TableLayoutPanel^ t, bool percent, float v)
    {
        t->RowStyles->Add(gcnew RowStyle(percent ? SizeType::Percent : SizeType::Absolute, v));
        t->RowCount = t->RowStyles->Count;
    }
    static void Col(TableLayoutPanel^ t, bool percent, float v)
    {
        t->ColumnStyles->Add(gcnew ColumnStyle(percent ? SizeType::Percent : SizeType::Absolute, v));
        t->ColumnCount = t->ColumnStyles->Count;
    }
    static RoundedPanel^ Card()
    {
        RoundedPanel^ c = gcnew RoundedPanel();
        c->Dock = DockStyle::Fill;
        c->Margin = System::Windows::Forms::Padding(8);
        c->Padding = System::Windows::Forms::Padding(18, 14, 18, 16);
        return c;
    }
    // The Current order card: the same rounded card, but on the coloured surface.
    static RoundedPanel^ OrderCard()
    {
        RoundedPanel^ c = Card();
        c->BackColor = UiKit::PanelBack();
        return c;
    }
    static Label^ Text(String^ text, float size, bool bold, Color fore)
    {
        Label^ l = gcnew Label();
        l->Text = text;
        l->AutoSize = false;
        l->Dock = DockStyle::Fill;
        l->TextAlign = ContentAlignment::MiddleLeft;
        l->Font = UiKit::Font(size, bold);
        l->ForeColor = fore;
        l->BackColor = UiKit::Card();
        l->Margin = System::Windows::Forms::Padding(0);
        return l;
    }
    static Label^ Align(String^ text, float size, bool bold, Color fore, ContentAlignment align)
    {
        Label^ l = Text(text, size, bold, fore);
        l->TextAlign = align;
        return l;
    }
    static Label^ Title(String^ text) { return Text(text, 12.5f, true, UiKit::Text()); }
    static Label^ Hint(String^ text) { return Text(text, 9.5f, false, UiKit::Muted()); }
    static void Stretch(Control^ c, int margin)
    {
        c->Dock = DockStyle::Fill;
        c->Margin = System::Windows::Forms::Padding(margin);
    }
};

// Shared visual styling for native controls. The normal WinForms input and hit testing stay in place.
ref class Finish abstract sealed
{
public:
    static void Field(TextBox^ t)
    {
        t->BackColor = UiKit::FieldBack();
        t->ForeColor = UiKit::Text();
        t->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
    }
    static void Field(NumericUpDown^ n)
    {
        n->BackColor = UiKit::FieldBack();
        n->ForeColor = UiKit::Text();
        n->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
    }
    static void Field(ComboBox^ c)
    {
        c->BackColor = UiKit::FieldBack();
        c->ForeColor = UiKit::Text();
        c->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
    }
    static void Table(ListView^ list)
    {
        list->BackColor = UiKit::Card();
        list->ForeColor = UiKit::Text();
        list->OwnerDraw = true;
        list->DrawColumnHeader += gcnew DrawListViewColumnHeaderEventHandler(&Finish::DrawHeader);
        list->DrawSubItem += gcnew DrawListViewSubItemEventHandler(&Finish::DrawCell);
    }
    // The order table on the coloured panel: a dark header band, cream rows, a gold marker on the
    // line that is selected. The same owner drawing as Table(), only the colours are the panel's.
    static void OrderTable(ListView^ list)
    {
        list->BackColor = UiKit::PanelBack();
        list->ForeColor = UiKit::PanelText();
        list->OwnerDraw = true;
        list->DrawColumnHeader += gcnew DrawListViewColumnHeaderEventHandler(&Finish::DrawPanelHeader);
        list->DrawSubItem += gcnew DrawListViewSubItemEventHandler(&Finish::DrawPanelCell);
    }
    // A label that sits on the coloured order panel instead of on a light card.
    static Label^ OnPanel(Label^ l)
    {
        l->BackColor = UiKit::PanelBack();
        return l;
    }
    static Label^ PanelHint(String^ text)
    {
        return OnPanel(Lay::Text(text, 9.5f, false, UiKit::PanelMuted()));
    }
    static Label^ PanelKicker(String^ text)
    {
        return OnPanel(Lay::Text(text, 8.5f, true, UiKit::PanelAccent()));
    }
    static Label^ Kicker(String^ text, bool dark)
    {
        Label^ l = Lay::Text(text, 8.5f, true, dark ? UiKit::Gold() : UiKit::Accent());
        if (dark) l->BackColor = UiKit::DarkCard();
        return l;
    }
    static Label^ DarkText(String^ text, float size, bool bold, Color foreground)
    {
        Label^ l = Lay::Text(text, size, bold, foreground);
        l->BackColor = UiKit::DarkCard();
        return l;
    }
    static void Header(Panel^ panel, String^ title, String^ tag)
    {
        // Compact vector-like monogram rendered using the same built-in label as the rest of the header.
        Label^ mark = UiKit::MakeLabel("C", 24, 25, 44, 44, 18.0f, false, UiKit::Header(), UiKit::Gold());
        mark->Font = UiKit::Display(18.0f);
        mark->TextAlign = ContentAlignment::MiddleCenter;
        panel->Controls->Add(mark);
        panel->Controls->Add(UiKit::MakeLabel(tag, 82, 17, 340, 22, 8.5f, true, UiKit::Gold(), UiKit::Header()));
        Label^ name = UiKit::MakeLabel(title, 82, 36, 400, 43, 24.0f, false, UiKit::OnHeader(), UiKit::Header());
        name->Font = UiKit::Display(24.0f);
        panel->Controls->Add(name);
        Panel^ line = gcnew Panel();
        line->BackColor = UiKit::Gold();
        line->Dock = DockStyle::Bottom;
        line->Height = 2;
        panel->Controls->Add(line);
    }
private:
    static void DrawPanelHeader(Object^ sender, DrawListViewColumnHeaderEventArgs^ e)
    {
        SolidBrush fill(UiKit::PanelField());
        e->Graphics->FillRectangle(% fill, e->Bounds);
        System::Drawing::Rectangle box = e->Bounds;
        box.Inflate(-8, 0);
        if (box.Width <= 0) return;
        TextFormatFlags align = e->Header->TextAlign == HorizontalAlignment::Right ? TextFormatFlags::Right : TextFormatFlags::Left;
        System::Drawing::Font^ font = UiKit::Font(8.5f, true);
        TextRenderer::DrawText(e->Graphics, e->Header->Text, font, box, UiKit::PanelAccent(),
            align | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        delete font;
    }
    static void DrawPanelCell(Object^ sender, DrawListViewSubItemEventArgs^ e)
    {
        ListView^ lv = safe_cast<ListView^>(sender);
        bool selected = e->Item->Selected && (lv->Focused || !lv->HideSelection);
        System::Drawing::Rectangle box = e->Bounds;
        box.Width = Math::Min(box.Width, e->Header->Width);
        SolidBrush fill(selected ? UiKit::PanelSelect() : UiKit::PanelBack());
        e->Graphics->FillRectangle(% fill, box);
        Pen rule(UiKit::PanelRule());
        e->Graphics->DrawLine(% rule, box.Left, box.Bottom - 1, box.Right, box.Bottom - 1);
        if (selected && e->ColumnIndex == 0) {
            SolidBrush stripe(UiKit::Gold());
            e->Graphics->FillRectangle(% stripe, box.Left, box.Top + 2, 3, Math::Max(0, box.Height - 4));
        }
        box.Inflate(-8, 0);
        if (box.Width <= 0) return;
        TextFormatFlags align = e->Header->TextAlign == HorizontalAlignment::Right ? TextFormatFlags::Right : TextFormatFlags::Left;
        TextRenderer::DrawText(e->Graphics, e->SubItem->Text, lv->Font, box, UiKit::PanelText(),
            align | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        if (e->Item->Focused && lv->Focused && e->ColumnIndex == 0) ControlPaint::DrawFocusRectangle(e->Graphics, e->Bounds);
    }
    static void DrawHeader(Object^ sender, DrawListViewColumnHeaderEventArgs^ e)
    {
        SolidBrush fill(UiKit::SoftFill());
        e->Graphics->FillRectangle(% fill, e->Bounds);
        System::Drawing::Rectangle box = e->Bounds;
        box.Inflate(-8, 0);
        if (box.Width <= 0) return;
        TextFormatFlags align = e->Header->TextAlign == HorizontalAlignment::Right ? TextFormatFlags::Right : TextFormatFlags::Left;
        System::Drawing::Font^ font = UiKit::Font(8.5f, true);
        TextRenderer::DrawText(e->Graphics, e->Header->Text, font, box, UiKit::Accent(),
            align | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        delete font;
    }
    static void DrawCell(Object^ sender, DrawListViewSubItemEventArgs^ e)
    {
        ListView^ lv = safe_cast<ListView^>(sender);
        bool selected = e->Item->Selected && (lv->Focused || !lv->HideSelection);
        System::Drawing::Rectangle box = e->Bounds;
        box.Width = Math::Min(box.Width, e->Header->Width);
        SolidBrush fill(selected ? UiKit::GoodFill() : UiKit::Card());
        e->Graphics->FillRectangle(% fill, box);
        Pen rule(UiKit::CellRule());
        e->Graphics->DrawLine(% rule, box.Left, box.Bottom - 1, box.Right, box.Bottom - 1);
        if (selected && e->ColumnIndex == 0) {
            SolidBrush stripe(UiKit::Sage());
            e->Graphics->FillRectangle(% stripe, box.Left, box.Top + 2, 3, Math::Max(0, box.Height - 4));
        }
        box.Inflate(-8, 0);
        if (box.Width <= 0) return;
        TextFormatFlags align = e->Header->TextAlign == HorizontalAlignment::Right ? TextFormatFlags::Right : TextFormatFlags::Left;
        TextRenderer::DrawText(e->Graphics, e->SubItem->Text, lv->Font, box, selected ? UiKit::Sage() : UiKit::Text(),
            align | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        if (e->Item->Focused && lv->Focused && e->ColumnIndex == 0) ControlPaint::DrawFocusRectangle(e->Graphics, e->Bounds);
    }
};

// One row of a receipt: a line of the order (Sub = false) or one priced part of it (Sub = true).
ref class ReceiptRow
{
public:
    String^ Text;
    String^ Price;
    bool Sub;
    ReceiptRow(String^ text, String^ price, bool sub) : Text(text), Price(price), Sub(sub) {}
};

// A styled replacement for the plain Windows MessageBox, so every popup matches the screens:
// borderless window, dark band with the title, card, rounded buttons.
//   Info()    a message with one Close button.
//   Ask()     a Yes/No question; the safe answer is the default button.
//   Receipt() a receipt: one row per order line, then subtotal, pricing, and the total in big type.
// Layout is a two-row grid (band 84 px, card below), the same shape as the other dialogs, so the
// band can never cover the content.
ref class StyledDialog : public Form
{
public:
    static void Info(IWin32Window^ owner, String^ title, String^ message)
    {
        StyledDialog^ d = gcnew StyledDialog(title, nullptr, 540, 320);
        d->SetBody(MessageBody(message), true);
        d->AddButton("Close", 1, System::Windows::Forms::DialogResult::OK, true);
        d->ShowDialog(owner);
    }

    static bool Ask(IWin32Window^ owner, String^ title, String^ message,
        String^ yesText, String^ noText, bool danger)
    {
        StyledDialog^ d = gcnew StyledDialog(title, nullptr, 560, 340);
        d->SetBody(MessageBody(message), true);
        d->AddButton(noText, 0, System::Windows::Forms::DialogResult::Cancel, true);
        d->AddButton(yesText, danger ? 2 : 1, System::Windows::Forms::DialogResult::OK, false);
        return d->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK;
    }

    static void Receipt(IWin32Window^ owner, String^ title, String^ subtitle,
        List<ReceiptRow^>^ rows,
        String^ subtotal, String^ pricing, String^ total)
    {
        int body = 0;
        for each(ReceiptRow ^ rr in rows)
            body += rr->Sub ? 22 : 28;
        int h = 212 + body + 120;   // band + card padding + rows + gap + subtotal + pricing + total + buttons
        if (h > 760) h = 760;
        StyledDialog^ d = gcnew StyledDialog(title, subtitle, 580, h);

        TableLayoutPanel^ g = Lay::Grid(UiKit::Card());
        Lay::Col(g, true, 100.0f);
        Lay::Col(g, false, 150.0f);
        int r = 0;
        for each(ReceiptRow ^ rr in rows) {
            Lay::Row(g, false, rr->Sub ? 22.0f : 28.0f);
            Label^ left = Lay::Align(rr->Text, rr->Sub ? 9.5f : 10.5f, !rr->Sub,
                rr->Sub ? UiKit::Muted() : UiKit::Text(), ContentAlignment::MiddleLeft);
            if (rr->Sub) left->Padding = System::Windows::Forms::Padding(18, 0, 0, 0);
            g->Controls->Add(left, 0, r);
            g->Controls->Add(Lay::Align(rr->Price, rr->Sub ? 9.5f : 10.5f, false,
                rr->Sub ? UiKit::Muted() : UiKit::Text(), ContentAlignment::MiddleRight), 1, r);
            ++r;
        }
        Lay::Row(g, false, 12.0f);   // breathing space between the lines and the figures
        ++r;
        Lay::Row(g, false, 28.0f);
        Label^ sub = Lay::Align(subtotal, 10.0f, false, UiKit::Muted(), ContentAlignment::MiddleLeft);
        g->Controls->Add(sub, 0, r);
        g->SetColumnSpan(sub, 2);
        ++r;
        Lay::Row(g, false, 28.0f);
        Label^ pr = Lay::Align(pricing, 10.0f, false, UiKit::Muted(), ContentAlignment::MiddleLeft);
        g->Controls->Add(pr, 0, r);
        g->SetColumnSpan(pr, 2);
        ++r;
        Lay::Row(g, false, 52.0f);
        Label^ totalLabel = Lay::Align("Total", 12.5f, true, UiKit::Text(), ContentAlignment::MiddleLeft);
        totalLabel->BackColor = UiKit::SoftFill();
        totalLabel->Padding = System::Windows::Forms::Padding(12, 0, 0, 0);
        Label^ totalValue = Lay::Align(total, 18.0f, true, UiKit::Accent(), ContentAlignment::MiddleRight);
        totalValue->BackColor = UiKit::SoftFill();
        totalValue->Padding = System::Windows::Forms::Padding(0, 0, 12, 0);
        g->Controls->Add(totalLabel, 0, r);
        g->Controls->Add(totalValue, 1, r);

        // The grid keeps its own height and sits at the top of the body, so a receipt with many
        // lines scrolls inside the body instead of squeezing the total off the bottom.
        g->Dock = DockStyle::Top;
        g->Height = body + 12 + 28 + 28 + 52;
        d->SetBody(g, false);
        d->AddButton("Close", 1, System::Windows::Forms::DialogResult::OK, true);
        d->ShowDialog(owner);
    }

private:
    Panel^ body_;
    TableLayoutPanel^ bar_;

    StyledDialog(String^ title, String^ subtitle, int width, int height)
    {
        Text = title;
        ClientSize = System::Drawing::Size(width, height);
        StartPosition = FormStartPosition::CenterParent;
        BackColor = UiKit::PageBack();
        Font = UiKit::Font(10.0f, false);
        ForeColor = UiKit::Text();
        MinimizeBox = false;
        MaximizeBox = false;
        ShowInTaskbar = false;
        // No window caption: the dark band is the title, so nothing sits over the content.
        FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;

        TableLayoutPanel^ root = Lay::Grid(UiKit::PageBack());
        root->Padding = System::Windows::Forms::Padding(0);
        Lay::Col(root, true, 100.0f);
        Lay::Row(root, false, 84.0f);    // 0: the dark band
        Lay::Row(root, true, 100.0f);    // 1: the card

        Panel^ band = gcnew Panel();
        band->Dock = DockStyle::Fill;
        band->BackColor = UiKit::Header();
        band->Margin = System::Windows::Forms::Padding(0);
        TableLayoutPanel^ bt = Lay::Grid(UiKit::Header());
        Lay::Col(bt, true, 100.0f);
        Lay::Row(bt, false, 38.0f);
        Lay::Row(bt, false, 24.0f);
        bt->Padding = System::Windows::Forms::Padding(22, 12, 22, 10);   // 12 + 38 + 24 + 10 = 84
        Label^ t1 = Lay::Align(title, 17.0f, false, UiKit::OnHeader(), ContentAlignment::MiddleLeft);
        t1->Font = UiKit::Display(17.0f);
        t1->BackColor = UiKit::Header();
        bt->Controls->Add(t1, 0, 0);
        if (subtitle != nullptr && subtitle->Length > 0) {
            Label^ t2 = Lay::Align(subtitle, 9.5f, false, UiKit::HeaderMuted(), ContentAlignment::MiddleLeft);
            t2->BackColor = UiKit::Header();
            bt->Controls->Add(t2, 0, 1);
        }
        band->Controls->Add(bt);
        root->Controls->Add(band, 0, 0);

        RoundedPanel^ card = gcnew RoundedPanel();
        card->Dock = DockStyle::Fill;
        card->Margin = System::Windows::Forms::Padding(16, 14, 16, 14);
        card->Padding = System::Windows::Forms::Padding(18, 14, 18, 16);

        TableLayoutPanel^ inner = Lay::Grid(UiKit::Card());
        Lay::Col(inner, true, 100.0f);
        Lay::Row(inner, true, 100.0f);   // 0: the content
        Lay::Row(inner, false, 52.0f);   // 1: the buttons

        body_ = gcnew Panel();
        body_->Dock = DockStyle::Fill;
        body_->BackColor = UiKit::Card();
        body_->AutoScroll = true;
        body_->Margin = System::Windows::Forms::Padding(0, 0, 0, 8);
        inner->Controls->Add(body_, 0, 0);

        bar_ = Lay::Grid(UiKit::Card());
        Lay::Row(bar_, true, 100.0f);
        inner->Controls->Add(bar_, 0, 1);

        card->Controls->Add(inner);
        root->Controls->Add(card, 0, 1);
        Controls->Add(root);
    }

    void SetBody(Control^ c, bool fill)
    {
        if (fill) c->Dock = DockStyle::Fill;
        body_->Controls->Add(c);
    }

    // kind: 0 outlined, 1 filled accent, 2 filled danger.
    void AddButton(String^ text, int kind, System::Windows::Forms::DialogResult result, bool isDefault)
    {
        // One filler column on the left, then a fixed slot per button, so the buttons sit on the
        // right and a single button does not stretch across the whole dialog.
        if (bar_->ColumnCount == 0)
            Lay::Col(bar_, true, 100.0f);
        Lay::Col(bar_, false, 150.0f);
        int col = bar_->ColumnCount - 1;
        RoundButton^ b = Buttons::Make(text, 0, 0, 140, 40);
        if (kind == 0) Buttons::Outlined(b);
        else if (kind == 2) Buttons::Danger(b);
        Lay::Stretch(b, 4);
        b->DialogResult = result;
        bar_->Controls->Add(b, col, 0);
        if (isDefault) AcceptButton = b;
        if (result == System::Windows::Forms::DialogResult::Cancel) CancelButton = b;
    }

    // Short text is a wrapping label; long text (a database error) gets a read-only box so it
    // can be scrolled and copied.
    static Control^ MessageBody(String^ message)
    {
        if (message->Length <= 240) {
            Label^ l = Lay::Align(message, 10.5f, false, UiKit::Text(), ContentAlignment::TopLeft);
            l->Padding = System::Windows::Forms::Padding(2, 4, 2, 4);
            return l;
        }
        TextBox^ t = gcnew TextBox();
        t->Multiline = true;
        t->ReadOnly = true;
        t->WordWrap = true;
        t->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
        t->BorderStyle = System::Windows::Forms::BorderStyle::None;
        t->BackColor = UiKit::Card();
        t->ForeColor = UiKit::Text();
        t->Font = UiKit::Font(10.0f, false);
        t->TabStop = false;
        t->Text = message;
        return t;
    }
};
