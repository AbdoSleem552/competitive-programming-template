from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token, Whitespace,
)

class CpVscodeDarkModernStyle(Style):
    name = "cp-vscode-dark-modern"

    background_color = "#1E1E1E"
    highlight_color  = "#264F78"        # VS Code selection blue
    line_number_color = "#858585"
    line_number_background_color = "#1E1E1E"
    line_number_special_color = "#C6C6C6"
    line_number_special_background_color = "#252526"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                          "#D4D4D4",
        Whitespace:                     "#3B3B3B",
        Text.Whitespace:                "",
        Error:                          "#F44747 bg:#2D1515",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                        "#6A9955",
        Comment.Single:                 "#6A9955",
        Comment.Multiline:              "#6A9955",
        Comment.Special:                "bold #6A9955",
        Comment.Preproc:                "#C586C0",        # #include, #define
        Comment.PreprocFile:            "#CE9178",        # <iostream>, "file.h"

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                        "#569CD6",        # def, class, etc.
        Keyword.Control:                "#C586C0",        # if, for, while, return (Purple)
        Keyword.Control.Import:         "#C586C0",        # import, from
        Keyword.Constant:               "#569CD6",        # true, false, None
        Keyword.Declaration:            "#569CD6",        # struct, class, enum
        Keyword.Namespace:              "#C586C0",        # using, namespace
        Keyword.Pseudo:                 "#569CD6",
        Keyword.Reserved:               "#569CD6",
        Keyword.Type:                   "#569CD6",        # Built-in Types like int (Blue)

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#D4D4D4",        # =, +, -, <, > (Default foreground)
        Operator.Word:                  "#569CD6",        # and, or, not, in, is
        Punctuation:                    "#D4D4D4",        # { } [ ] ( ) : , .
        Punctuation.Marker:             "#D4D4D4",
        Token.Punctuation.Bracket0:     "#FFD700",
        Token.Punctuation.Bracket1:     "#DA70D6",
        Token.Punctuation.Bracket2:     "#179FFF",

        # ── Names (Variables, Functions, Classes) ───────────────────────
        Name:                           "#9CDCFE",        # Variables (Light Blue)
        Name.Attribute:                 "#9CDCFE",        # .property or .attribute
        Name.Builtin:                   "#DCDCAA",        # Built-in functions like print(), len()
        Name.Builtin.Pseudo:            "#569CD6",        # self, this
        Name.Class:                     "#4EC9B0",        # ClassName (Teal)
        Name.Constant:                  "#4FC1FF",        # CONSTANT_VARS (Brighter blue)
        Name.Decorator:                 "#DCDCAA",        # @decorator
        Name.Entity:                    "#4EC9B0",
        Name.Exception:                 "#4EC9B0",        # Error classes
        Name.Function:                  "#DCDCAA",        # function_name (Yellow/Gold)
        Name.Function.Magic:            "#DCDCAA",        # __init__
        Name.Label:                     "#9CDCFE",
        Name.Namespace:                 "#4EC9B0",        # Modules/Packages
        Name.Property:                  "#9CDCFE",        # Member variables
        Name.Tag:                       "#569CD6",        # HTML/XML Tags
        Name.Variable:                  "#9CDCFE",        # Variables (Light Blue)
        Name.Variable.Class:            "#9CDCFE",
        Name.Variable.Global:           "#9CDCFE",
        Name.Variable.Instance:         "#9CDCFE",
        Name.Variable.Magic:            "#9CDCFE",

        # ── Literals (Strings & Numbers) ────────────────────────────────
        String:                         "#CE9178",        # Strings (Orange/Brown)
        String.Affix:                   "#569CD6",        # f, r, b prefixes
        String.Char:                    "#CE9178",
        String.Doc:                     "#6A9955",        # Docstrings (usually colored as comments)
        String.Double:                  "#CE9178",
        String.Escape:                  "#D7BA7D",        # \n, \t (Yellow/Orange escape codes)
        String.Heredoc:                 "#CE9178",
        String.Interpol:                "#9CDCFE",        # Variables inside f-strings
        String.Regex:                   "#D16969",        # Regex (Red)
        String.Single:                  "#CE9178",
        String.Symbol:                  "#DCDCAA",

        Number:                         "#B5CEA8",        # Numbers (Light Green)
        Number.Bin:                     "#B5CEA8",
        Number.Float:                   "#B5CEA8",
        Number.Hex:                     "#B5CEA8",
        Number.Integer:                 "#B5CEA8",
        Number.Integer.Long:            "#B5CEA8",
        Number.Oct:                     "#B5CEA8",

        # ── Generic / diffs / tracebacks ───────────────────────────────
        Generic.Deleted:                "#F44747 bg:#2D1515",
        Generic.Emph:                   "italic",
        Generic.Error:                  "#F44747",
        Generic.Heading:                "bold #569CD6",
        Generic.Inserted:               "#B5CEA8 bg:#1E3324",
        Generic.Output:                 "#9DA5B4",
        Generic.Prompt:                 "bold #6A9955",
        Generic.Strong:                 "bold",
        Generic.Subheading:             "bold #C586C0",
        Generic.Traceback:              "#F44747",
        Generic.Underline:              "underline",
    }