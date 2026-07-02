"""
CP Modern Light — v2, tuned for reading comfort.

Two changes from v1:
  1. The background is a warm off-white (#FAF9F6) instead of stark #FFFFFF.
     Pure white next to dark text is the single biggest cause of eye strain
     in light editor themes (it forces the iris to constantly stop down);
     a slightly warm, slightly dimmed paper tone removes that glare while
     staying visually "white" at a glance.
  2. Every foreground colour was re-picked/darkened to clear ~4.5:1 contrast
     against that new background (WCAG AA for body text), so nothing feels
     washed out the way pale teals/golds can on a bright screen.

Same hue roles as before: blue keywords, gold functions, teal types,
green numbers, warm red-brown strings, green comments — just deeper and
calmer versions of each.
"""
from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token, Whitespace,
)


class CpModernLightStyle(Style):
    name = "cp-modern-light"

    background_color = "#FAF9F6"      # warm paper, not glaring #FFFFFF
    highlight_color = "#E4EBF5"       # soft blue-gray selection, not flat gray
    line_number_color = "#B3AFA6"
    line_number_background_color = "#FAF9F6"
    line_number_special_color = "#6E7781"
    line_number_special_background_color = "#EFEDE7"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                          "#242A2E",          # warm near-black, not flat #000
        Whitespace:                     "#E3E0D8",
        Text.Whitespace:                "",
        Error:                          "#B31D28 bg:#FFEBE9",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                        "italic #3E7A3E",   # muted forest green
        Comment.Single:                 "italic #3E7A3E",
        Comment.Multiline:              "italic #3E7A3E",
        Comment.Special:                "italic bold #3E7A3E",
        Comment.Preproc:                "noitalic #9A2FBF",
        Comment.PreprocFile:            "noitalic #8A2A17",

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                        "bold #0550AE",     # deep, calm blue
        Keyword.Constant:               "bold #0550AE",
        Keyword.Declaration:            "bold #0550AE",
        Keyword.Namespace:              "bold #9A2FBF",
        Keyword.Pseudo:                 "#0550AE",
        Keyword.Reserved:               "bold #0550AE",
        Keyword.Type:                   "#0F6E68",          # deep teal, readable at small sizes

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#B31D28",          # brick red, less shouty than pure red
        Operator.Word:                  "bold #0550AE",
        Punctuation:                    "#3A3D42",
        Punctuation.Marker:             "#3A3D42",

        # ── Names ───────────────────────────────────────────────────────
        Name:                           "#242A2E",
        Name.Attribute:                 "#B3540E",          # warm amber, softer than orange-red
        Name.Builtin:                   "#0F6E68",
        Name.Builtin.Pseudo:            "bold #0550AE",
        Name.Class:                     "bold #0F6E68",
        Name.Constant:                  "#0550AE",
        Name.Decorator:                 "#9A2FBF",
        Name.Entity:                    "#7A5A0E",
        Name.Exception:                 "bold #8A2A17",
        Name.Function:                  "#7A5A0E",          # deep gold-brown (function calls)
        Name.Function.Magic:            "italic #7A5A0E",
        Name.Label:                     "#7A5A0E",
        Name.Namespace:                 "#0F6E68",
        Name.Property:                  "#0B4A9E",
        Name.Tag:                       "bold #0550AE",
        Name.Variable:                  "#242A2E",
        Name.Variable.Class:            "italic #0B4A9E",
        Name.Variable.Global:           "bold #0B4A9E",
        Name.Variable.Instance:         "italic #0B4A9E",
        Name.Variable.Magic:            "italic #0B4A9E",

        # ── Literals ────────────────────────────────────────────────────
        String:                         "#8A2A17",          # warm brick-brown, calmer than #A31515
        String.Affix:                   "#0550AE",
        String.Char:                    "#8A2A17",
        String.Doc:                     "italic #3E7A3E",
        String.Double:                  "#8A2A17",
        String.Escape:                  "bold #B34700",
        String.Heredoc:                 "#8A2A17",
        String.Interpol:                "#0550AE",
        String.Regex:                   "#8A1F4E",
        String.Single:                  "#8A2A17",
        String.Symbol:                  "#0550AE",

        Number:                         "#116329",          # deep, legible green
        Number.Bin:                     "#116329",
        Number.Float:                   "#116329",
        Number.Hex:                     "#116329",
        Number.Integer:                 "#116329",
        Number.Integer.Long:            "#116329",
        Number.Oct:                     "#116329",

        # ── Generic / diffs / tracebacks ───────────────────────────────
        Generic.Deleted:                "#8A2A17 bg:#FFEBE9",
        Generic.Emph:                   "italic",
        Generic.Error:                  "#8A2A17",
        Generic.Heading:                "bold #0550AE",
        Generic.Inserted:               "#116329 bg:#DAFBE1",
        Generic.Output:                 "#3A3D42",
        Generic.Prompt:                 "bold #3E7A3E",
        Generic.Strong:                 "bold",
        Generic.Subheading:             "bold #9A2FBF",
        Generic.Traceback:              "#8A2A17",
        Generic.Underline:              "underline",
    }