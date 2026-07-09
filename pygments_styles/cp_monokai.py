"""
CP Monokai — A faithful Monokai recreation with enhanced C++ semantic
differentiation.  Based on the original Monokai colour palette.
"""
from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token,
)


class CpMonokaiStyle(Style):
    name = "cp-monokai"
    background_color = "#272822"
    highlight_color = "#3E3D32"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                     "#F8F8F2",
        Text.Whitespace:           "",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                   "italic #75715E",
        Comment.Preproc:           "noitalic #F92672",
        Comment.PreprocFile:       "noitalic #E6DB74",

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                   "#F92672",              # magenta-pink
        Keyword.Type: "#F92672",       # italic cyan — types
        Keyword.Constant:          "#AE81FF",              # purple — constants

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                  "#F92672",
        Operator.Word:             "#F92672",
        Punctuation:               "#F8F8F2",
        Token.Punctuation.Bracket0:     "#FFD700",
        Token.Punctuation.Bracket1:     "#DA70D6",
        Token.Punctuation.Bracket2:     "#179FFF",

        # ── Names ───────────────────────────────────────────────────────
        Name:                      "#F8F8F2",
        Name.Function:             "#A6E22E",              # green — function names
        Name.Class: "italic #66D9EF",         # bold green — class names
        Name.Namespace:            "italic #66D9EF",       # italic cyan — namespaces
        Name.Builtin:              "#AE81FF",              # purple — builtins
        Name.Decorator:            "#A6E22E",
        Name.Exception:            "bold #A6E22E",
        Name.Variable:             "#F8F8F2",
        Name.Constant:             "#AE81FF",
        Name.Label:                "#F8F8F2",
        Name.Entity:               "#F8F8F2",
        Name.Attribute:            "#A6E22E",
        Name.Tag:                  "#F92672",

        # ── Literals ────────────────────────────────────────────────────
        String:                    "#E6DB74",
        String.Escape:             "bold #AE81FF",
        String.Regex:              "#E6DB74",
        String.Char:               "#E6DB74",
        Number:                    "#AE81FF",

        # ── Generic ────────────────────────────────────────────────────
        Generic.Heading:           "bold #F8F8F2",
        Generic.Subheading:        "bold #75715E",
        Generic.Deleted:           "#F92672",
        Generic.Inserted:          "#A6E22E",
        Generic.Error:             "#F92672",
        Generic.Emph:              "italic",
        Generic.Strong:            "bold",
        Generic.Prompt:            "bold #75715E",
        Generic.Output:            "#75715E",
        Generic.Traceback:         "#F92672",

        Error:                     "#F92672 bg:#1E0010",
    }
