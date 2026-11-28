"""
CP Modern Dark — matches the near-black navy editor theme in the reference
screenshot (deep charcoal-navy background, soft blue keywords, teal types,
warm gold functions, muted green comments). Same hue roles as CP Modern
Light / CP Modern Dark Gray, just pushed to a true dark background instead
of white or mid-gray.
"""
from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token, Whitespace,
)


class CpModernDarkStyle(Style):
    name = "cp-modern-dark"

    background_color = "#181A22"      # near-black navy, matches the screenshot
    highlight_color = "#2A3040"       # muted steel-blue selection
    line_number_color = "#4B4F5C"
    line_number_background_color = "#181A22"
    line_number_special_color = "#7A7F8C"
    line_number_special_background_color = "#20222C"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                          "#D4D8E0",
        Whitespace:                     "#2A2D36",
        Text.Whitespace:                "",
        Error:                          "#F7768E bg:#3A1E28",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                        "italic #7FAF6A",
        Comment.Single:                 "italic #7FAF6A",
        Comment.Multiline:              "italic #7FAF6A",
        Comment.Special:                "italic bold #7FAF6A",
        Comment.Preproc:                "noitalic #C586C0",
        Comment.PreprocFile:            "noitalic #CE9178",

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                        "bold #7AA2F7",     # for/if/return/while
        Keyword.Constant:               "bold #7AA2F7",     # true/false/nullptr
        Keyword.Declaration:            "bold #7AA2F7",     # let/const/var/def
        Keyword.Namespace:              "bold #C586C0",     # import/using/include
        Keyword.Pseudo:                 "#7AA2F7",
        Keyword.Reserved:               "bold #7AA2F7",
        Keyword.Type: "bold #7AA2F7",          # int/void/char/bool

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#D97993",          # =, +, -, <, >, etc.
        Operator.Word:                  "bold #7AA2F7",     # and/or/not/in
        Punctuation:                    "#B8BCC6",
        Punctuation.Marker:             "#B8BCC6",
        Token.Punctuation.Bracket0:     "#FFD700",
        Token.Punctuation.Bracket1:     "#DA70D6",
        Token.Punctuation.Bracket2:     "#179FFF",

        # ── Names ───────────────────────────────────────────────────────
        Name:                           "#D4D8E0",
        Name.Attribute:                 "#E8A25C",          # tag/prop attrs
        Name.Builtin:                   "#4EC9B0",          # STL / builtin funcs
        Name.Builtin.Pseudo:            "bold #7AA2F7",     # self / this
        Name.Class: "#4EC9B0",     # class/struct names
        Name.Constant:                  "#7AA2F7",
        Name.Decorator:                 "#C586C0",
        Name.Entity:                    "#E5C07B",
        Name.Exception:                 "bold #F48771",
        Name.Function:                  "#E5C07B",          # warm gold — call sites
        Name.Function.Magic:            "italic #E5C07B",
        Name.Label:                     "#E5C07B",
        Name.Namespace:                 "#4EC9B0",          # std, etc.
        Name.Property:                  "#9CDCFE",
        Name.Tag:                       "bold #7AA2F7",
        Name.Variable:                  "#D4D8E0",
        Name.Variable.Class:            "italic #9CDCFE",
        Name.Variable.Global:           "bold #9CDCFE",
        Name.Variable.Instance:         "italic #9CDCFE",
        Name.Variable.Magic:            "italic #9CDCFE",

        # ── Literals ────────────────────────────────────────────────────
        String:                         "#CE9178",          # warm strings
        String.Affix:                   "#7AA2F7",          # f/r/b prefixes
        String.Char:                    "#CE9178",
        String.Doc:                     "italic #7FAF6A",
        String.Double:                  "#CE9178",
        String.Escape:                  "bold #D7BA7D",
        String.Heredoc:                 "#CE9178",
        String.Interpol:                "#7AA2F7",
        String.Regex:                   "#D97993",
        String.Single:                  "#CE9178",
        String.Symbol:                  "#7AA2F7",

        Number:                         "#B5CEA8",          # numbers
        Number.Bin:                     "#B5CEA8",
        Number.Float:                   "#B5CEA8",
        Number.Hex:                     "#B5CEA8",
        Number.Integer:                 "#B5CEA8",
        Number.Integer.Long:            "#B5CEA8",
        Number.Oct:                     "#B5CEA8",

        # ── Generic / diffs / tracebacks ───────────────────────────────
        Generic.Deleted:                "#F7768E bg:#341E24",
        Generic.Emph:                   "italic",
        Generic.Error:                  "#F7768E",
        Generic.Heading:                "bold #7AA2F7",
        Generic.Inserted:               "#B5CEA8 bg:#1E3324",
        Generic.Output:                 "#9AA0AC",
        Generic.Prompt:                 "bold #7FAF6A",
        Generic.Strong:                 "bold",
        Generic.Subheading:             "bold #C586C0",
        Generic.Traceback:              "#F7768E",
        Generic.Underline:              "underline",
    }