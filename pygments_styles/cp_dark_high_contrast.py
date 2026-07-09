from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token, Whitespace,
)

class CpDarkHighContrastStyle(Style):
    name = "cp-dark-high-contrast"

    background_color = "#000000"
    highlight_color  = "#3377B2"        # brighter selection
    line_number_color = "#858585"
    line_number_background_color = "#000000"
    line_number_special_color = "#C6C6C6"
    line_number_special_background_color = "#111111"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                          "#F4F4F4",
        Whitespace:                     "#222222",
        Text.Whitespace:                "",
        Error:                          "#FF6B6B bg:#4A1111",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                        "#7CD470",
        Comment.Single:                 "#7CD470",
        Comment.Multiline:              "#7CD470",
        Comment.Special:                "bold #7CD470",
        Comment.Preproc:                "#E587DE",        # #include, #define
        Comment.PreprocFile:            "#F0A381",        # <iostream>, "file.h"

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                        "#5EBDF0",        # def, class, etc.
        Keyword.Control:                "#E587DE",        # if, for, while, return (Purple)
        Keyword.Control.Import:         "#E587DE",        # import, from
        Keyword.Constant:               "#5EBDF0",        # true, false, None
        Keyword.Declaration:            "#5EBDF0",        # struct, class, enum
        Keyword.Namespace:              "#E587DE",        # using, namespace
        Keyword.Pseudo:                 "#5EBDF0",
        Keyword.Reserved:               "#5EBDF0",
        Keyword.Type:                   "#5EBDF0",        # Built-in Types like int (Blue)

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#F4F4F4",        # =, +, -, <, > (Default foreground)
        Operator.Word:                  "#5EBDF0",        # and, or, not, in, is
        Punctuation:                    "#F4F4F4",        # { } [ ] ( ) : , .
        Punctuation.Marker:             "#F4F4F4",
        Token.Punctuation.Bracket0:     "#FFDD33",        # Brighter Gold
        Token.Punctuation.Bracket1:     "#E58CE2",        # Brighter Orchid
        Token.Punctuation.Bracket2:     "#33AFFF",        # Brighter Blue

        # ── Names (Variables, Functions, Classes) ───────────────────────
        Name:                           "#AEE2FF",        # Variables (Light Blue)
        Name.Attribute:                 "#AEE2FF",        # .property or .attribute
        Name.Builtin:                   "#F5EB8C",        # Built-in functions like print(), len()
        Name.Builtin.Pseudo:            "#5EBDF0",        # self, this
        Name.Class:                     "#58E0C4",        # ClassName (Teal/Green)
        Name.Constant:                  "#66CFFF",        # CONSTANT_VARS (Brighter blue)
        Name.Decorator:                 "#F5EB8C",        # @decorator
        Name.Entity:                    "#58E0C4",
        Name.Exception:                 "#58E0C4",        # Error classes
        Name.Function:                  "#F5EB8C",        # function_name (Yellow/Gold)
        Name.Function.Magic:            "#F5EB8C",        # __init__
        Name.Label:                     "#AEE2FF",
        Name.Namespace:                 "#58E0C4",        # Modules/Packages
        Name.Property:                  "#AEE2FF",        # Member variables
        Name.Tag:                       "#5EBDF0",        # HTML/XML Tags
        Name.Variable:                  "#AEE2FF",        # Variables (Light Blue)
        Name.Variable.Class:            "#AEE2FF",
        Name.Variable.Global:           "#AEE2FF",
        Name.Variable.Instance:         "#AEE2FF",
        Name.Variable.Magic:            "#AEE2FF",

        # ── Literals (Strings & Numbers) ────────────────────────────────
        String:                         "#F0A381",        # Strings (Orange/Brown)
        String.Affix:                   "#5EBDF0",        # f, r, b prefixes
        String.Char:                    "#F0A381",
        String.Doc:                     "#7CD470",        # Docstrings (usually colored as comments)
        String.Double:                  "#F0A381",
        String.Escape:                  "#F5D08C",        # \n, \t (Yellow/Orange escape codes)
        String.Heredoc:                 "#F0A381",
        String.Interpol:                "#AEE2FF",        # Variables inside f-strings
        String.Regex:                   "#FF8585",        # Regex (Red)
        String.Single:                  "#F0A381",
        String.Symbol:                  "#F5EB8C",

        Number:                         "#BFE3A4",        # Numbers (Light Green)
        Number.Bin:                     "#BFE3A4",
        Number.Float:                   "#BFE3A4",
        Number.Hex:                     "#BFE3A4",
        Number.Integer:                 "#BFE3A4",
        Number.Integer.Long:            "#BFE3A4",
        Number.Oct:                     "#BFE3A4",

        # ── Generic / diffs / tracebacks ───────────────────────────────
        Generic.Deleted:                "#FF6B6B bg:#4A1111",
        Generic.Emph:                   "italic",
        Generic.Error:                  "#FF6B6B",
        Generic.Heading:                "bold #5EBDF0",
        Generic.Inserted:               "#BFE3A4 bg:#11331B",
        Generic.Output:                 "#B0B8C6",
        Generic.Prompt:                 "bold #7CD470",
        Generic.Strong:                 "bold",
        Generic.Subheading:             "bold #E587DE",
        Generic.Traceback:              "#FF6B6B",
        Generic.Underline:              "underline",
    }