from pygments.style import Style
from pygments.token import (
    Comment, Error, Generic, Keyword, Literal, Name, Number,
    Operator, Other, Punctuation, String, Text, Token, Whitespace,
)

class CpLightHighContrastStyle(Style):
    name = "cp-light-high-contrast"

    background_color = "#FFFFFF"
    highlight_color  = "#ADD6FF"        # bright blue selection
    line_number_color = "#333333"
    line_number_background_color = "#F0F0F0"
    line_number_special_color = "#000000"
    line_number_special_background_color = "#E0E0E0"

    styles = {
        # ── Base ────────────────────────────────────────────────────────
        Token:                          "#000000",
        Whitespace:                     "#E0E0E0",
        Text.Whitespace:                "",
        Error:                          "#E51400 bg:#FFEEEE",

        # ── Comments ────────────────────────────────────────────────────
        Comment:                        "#008000",
        Comment.Single:                 "#008000",
        Comment.Multiline:              "#008000",
        Comment.Special:                "bold #008000",
        Comment.Preproc:                "#800080",        # #include, #define
        Comment.PreprocFile:            "#A31515",        # <iostream>, "file.h"

        # ── Keywords ────────────────────────────────────────────────────
        Keyword:                        "#0000FF",        # def, class, etc.
        Keyword.Control:                "#800080",        # if, for, while, return (Purple)
        Keyword.Control.Import:         "#800080",        # import, from
        Keyword.Constant:               "#0000FF",        # true, false, None
        Keyword.Declaration:            "#0000FF",        # struct, class, enum
        Keyword.Namespace:              "#800080",        # using, namespace
        Keyword.Pseudo:                 "#0000FF",
        Keyword.Reserved:               "#0000FF",
        Keyword.Type:                   "#0000FF",        # Built-in Types like int (Blue)

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#000000",        # =, +, -, <, > (Default foreground)
        Operator.Word:                  "#0000FF",        # and, or, not, in, is
        Punctuation:                    "#000000",        # { } [ ] ( ) : , .
        Punctuation.Marker:             "#000000",
        Token.Punctuation.Bracket0:     "#B38B00",        # Dark Gold
        Token.Punctuation.Bracket1:     "#A62B99",        # Dark Orchid
        Token.Punctuation.Bracket2:     "#005C99",        # Dark Blue

        # ── Names (Variables, Functions, Classes) ───────────────────────
        Name:                           "#001080",        # Variables (Dark Blue)
        Name.Attribute:                 "#001080",        # .property or .attribute
        Name.Builtin:                   "#795E26",        # Built-in functions like print(), len()
        Name.Builtin.Pseudo:            "#0000FF",        # self, this
        Name.Class:                     "#267F99",        # ClassName (Teal)
        Name.Constant:                  "#0070C1",        # CONSTANT_VARS
        Name.Decorator:                 "#795E26",        # @decorator
        Name.Entity:                    "#267F99",
        Name.Exception:                 "#267F99",        # Error classes
        Name.Function:                  "#795E26",        # function_name (Yellow/Brown)
        Name.Function.Magic:            "#795E26",        # __init__
        Name.Label:                     "#001080",
        Name.Namespace:                 "#267F99",        # Modules/Packages
        Name.Property:                  "#001080",        # Member variables
        Name.Tag:                       "#0000FF",        # HTML/XML Tags
        Name.Variable:                  "#001080",        # Variables
        Name.Variable.Class:            "#001080",
        Name.Variable.Global:           "#001080",
        Name.Variable.Instance:         "#001080",
        Name.Variable.Magic:            "#001080",

        # ── Literals (Strings & Numbers) ────────────────────────────────
        String:                         "#A31515",        # Strings (Dark Red)
        String.Affix:                   "#0000FF",        # f, r, b prefixes
        String.Char:                    "#A31515",
        String.Doc:                     "#008000",        # Docstrings
        String.Double:                  "#A31515",
        String.Escape:                  "#EE0000",        # \n, \t (Red escape codes)
        String.Heredoc:                 "#A31515",
        String.Interpol:                "#001080",        # Variables inside f-strings
        String.Regex:                   "#811F3F",        # Regex
        String.Single:                  "#A31515",
        String.Symbol:                  "#795E26",

        Number:                         "#098658",        # Numbers (Dark Green)
        Number.Bin:                     "#098658",
        Number.Float:                   "#098658",
        Number.Hex:                     "#098658",
        Number.Integer:                 "#098658",
        Number.Integer.Long:            "#098658",
        Number.Oct:                     "#098658",

        # ── Generic / diffs / tracebacks ───────────────────────────────
        Generic.Deleted:                "#E51400 bg:#FFEEEE",
        Generic.Emph:                   "italic",
        Generic.Error:                  "#E51400",
        Generic.Heading:                "bold #0000FF",
        Generic.Inserted:               "#098658 bg:#E6FFED",
        Generic.Output:                 "#333333",
        Generic.Prompt:                 "bold #008000",
        Generic.Strong:                 "bold",
        Generic.Subheading:             "bold #800080",
        Generic.Traceback:              "#E51400",
        Generic.Underline:              "underline",
    }