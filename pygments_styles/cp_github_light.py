"""
CP GitHub Light — A modern GitHub-inspired Pygments style with rich C++ token
differentiation.  Closely follows the GitHub 2024+ editor palette.
"""
from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token,
)


class CpGithubLightStyle(Style):
    name = "cp-github-light"
    background_color = "#F6F8FA"
    highlight_color = "#F1F8FF"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                     "#24292F",
        Text.Whitespace:           "",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                   "italic #6E7781",
        Comment.Preproc:           "noitalic #CF222E",
        Comment.PreprocFile:       "noitalic #0A3069",

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                   "bold #CF222E",         # if / for / while / return / struct
        Keyword.Type: "bold #CF222E",              # int / void / char / bool / long
        Keyword.Constant:          "bold #0550AE",         # true / false

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                  "#24292F",
        Operator.Word:             "bold #CF222E",
        Punctuation:               "#24292F",
        Token.Punctuation.Bracket0:     "#FFD700",
        Token.Punctuation.Bracket1:     "#DA70D6",
        Token.Punctuation.Bracket2:     "#179FFF",

        # ── Names ───────────────────────────────────────────────────────
        Name:                      "#24292F",
        Name.Function:             "#8250DF",              # function declarations
        Name.Class: "#0550AE",         # class / struct names
        Name.Namespace:            "#0550AE",              # std, etc.
        Name.Builtin:              "#0550AE",              # nullptr, false, true
        Name.Decorator:            "#CF222E",
        Name.Exception:            "bold #CF222E",
        Name.Variable:             "#24292F",
        Name.Constant:             "#0550AE",
        Name.Label:                "#953800",
        Name.Entity:               "#953800",
        Name.Attribute:            "#116329",
        Name.Tag:                  "#116329",

        # ── Literals ────────────────────────────────────────────────────
        String:                    "#0A3069",
        String.Escape:             "bold #0550AE",
        String.Regex:              "#0A3069",
        String.Char:               "#0A3069",
        Number:                    "#0550AE",

        # ── Generic (diffs, errors, etc.) ───────────────────────────────
        Generic.Heading:           "bold #0550AE",
        Generic.Subheading:        "bold #8250DF",
        Generic.Deleted:           "#82071E bg:#FFD7D5",
        Generic.Inserted:          "#116329 bg:#DAFBE1",
        Generic.Error:             "#CF222E",
        Generic.Emph:              "italic",
        Generic.Strong:            "bold",
        Generic.Prompt:            "bold #6E7781",
        Generic.Output:            "#6E7781",
        Generic.Traceback:         "#CF222E",

        Error:                     "#CF222E",
    }
