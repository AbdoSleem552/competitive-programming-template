"""
CP Solarized Light — Ethan Schoonover's Solarized Light palette adapted for
rich C++ semantic token differentiation.
"""
from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token,
)


class CpSolarizedLightStyle(Style):
    name = "cp-solarized-light"
    background_color = "#FDF6E3"
    highlight_color = "#EEE8D5"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                     "#657B83",              # base00
        Text.Whitespace:           "",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                   "italic #93A1A1",       # base1
        Comment.Preproc:           "noitalic #CB4B16",     # orange
        Comment.PreprocFile:       "noitalic #2AA198",     # cyan

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                   "bold #859900",         # green — control flow
        Keyword.Type: "bold #859900",              # yellow — types
        Keyword.Constant:          "bold #268BD2",         # blue — constants

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                  "#657B83",
        Operator.Word:             "bold #859900",
        Punctuation:               "#586E75",
        Token.Punctuation.Bracket0:     "#FFD700",
        Token.Punctuation.Bracket1:     "#DA70D6",
        Token.Punctuation.Bracket2:     "#179FFF",              # base01

        # ── Names ───────────────────────────────────────────────────────
        Name:                      "#657B83",
        Name.Function:             "#268BD2",              # blue — functions
        Name.Class: "#B58900",         # bold yellow — classes
        Name.Namespace:            "#6C71C4",              # violet — namespaces
        Name.Builtin:              "#268BD2",              # blue — builtins
        Name.Decorator:            "#CB4B16",
        Name.Exception:            "bold #CB4B16",
        Name.Variable:             "#268BD2",
        Name.Constant:             "#268BD2",
        Name.Label:                "#657B83",
        Name.Entity:               "#CB4B16",
        Name.Attribute:            "#657B83",
        Name.Tag:                  "#268BD2",

        # ── Literals ────────────────────────────────────────────────────
        String:                    "#2AA198",              # cyan
        String.Escape:             "bold #CB4B16",         # orange
        String.Regex:              "#D33682",              # magenta
        String.Char:               "#2AA198",
        Number:                    "#D33682",              # magenta

        # ── Generic ────────────────────────────────────────────────────
        Generic.Heading:           "bold #268BD2",
        Generic.Subheading:        "bold #6C71C4",
        Generic.Deleted:           "#DC322F",
        Generic.Inserted:          "#859900",
        Generic.Error:             "#DC322F",
        Generic.Emph:              "italic",
        Generic.Strong:            "bold",
        Generic.Prompt:            "bold #93A1A1",
        Generic.Output:            "#93A1A1",
        Generic.Traceback:         "#DC322F",

        Error:                     "#DC322F",
    }
