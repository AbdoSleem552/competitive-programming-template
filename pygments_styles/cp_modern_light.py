"""
CP Modern Light — "Calm Ink" edition (full detail pass, v3).

Why Keyword.Control changed (again):
  v2 gave control-flow (if/for/while/return) its own wine/maroon so it
  wouldn't collide with Decorator/Namespace purple. That solved the
  collision, but wine reads as "warning-adjacent" to a lot of eyes and
  isn't what people expect from modern light themes — GitHub Light,
  One Light, and VS Code's Light+ all put control-flow in a clear, light
  blue, distinct from a deeper blue used for declarations/types. That's
  a stronger, more familiar convention than inventing a new hue.

  v3 follows that convention: Keyword.Control is now a light sky-blue
  (#1477C9), sitting one step lighter/brighter than the deep declaration
  blue (#0550AE) used for Keyword/def/class. Same family, different
  weight — easy to read as "still a keyword" while remaining visually
  distinct from declarations at a glance.

  Bracket1 is decoupled from Keyword.Control now: with control-flow blue
  and Keyword also blue, tying them together would leave two of the three
  bracket-depth colors nearly identical. Bracket1 keeps an independent
  muted plum so all three bracket depths (amber / plum / blue) stay
  clearly distinguishable from each other.

Palette:
  Background     #FAF9F6   warm paper
  Base text      #242A2E   warm near-black
  Comments       #3E7A3E   muted forest green (italic)
  Preproc        #9A2FBF   purple
  Keywords       #0550AE   deep calm blue (bold)      — def/class/import decl.
  Control kw.    #1477C9   light sky-blue (bold)       — if/for/while/return/etc.
  Types          #0F6E68   deep teal
  Operators      #B31D28   brick red
  Attributes     #B3540E   warm amber
  Functions      #7A5A0E   gold-brown
  Classes        #0F6E68   deep teal (bold)
  Decorators     #9A2FBF   purple                     — unique to decorators/namespace
  Exceptions     #8A2A17   brick-brown (bold)
  Strings        #8A2A17   brick-brown
  Numbers        #116329   deep green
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
        Keyword.Control:                "bold #1477C9",     # if/for/while/return — light sky-blue, modern-editor convention
        Keyword.Control.Import:         "bold #1477C9",
        Keyword.Constant:               "bold #0550AE",
        Keyword.Declaration:            "bold #0550AE",
        Keyword.Namespace:              "bold #9A2FBF",
        Keyword.Pseudo:                 "#0550AE",
        Keyword.Reserved:               "bold #0550AE",
        Keyword.Type:                   "bold #0550AE",     # deep blue, distinct from STL types

        # ── Operators & Punctuation ─────────────────────────────────────
        Operator:                       "#B31D28",          # brick red, less shouty than pure red
        Operator.Word:                  "bold #0550AE",
        Punctuation:                    "#3A3D42",
        Punctuation.Marker:             "#3A3D42",
        Token.Punctuation.Bracket0:     "#B86A00",          # Gold/Bronze (highly distinct)
        Token.Punctuation.Bracket1:     "#990099",          # Strong Magenta/Purple
        Token.Punctuation.Bracket2:     "#0066CC",          # Vivid Blue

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
        Name.Function:                  "#8B5A00",          # deep gold (function calls)
        Name.Function.Magic:            "italic #8B5A00",
        Name.Label:                     "#8B5A00",
        Name.Namespace:                 "#0F6E68",
        Name.Property:                  "#0B4A9E",
        Name.Tag:                       "bold #0550AE",
        Name.Variable:                  "#242A2E",
        Name.Variable.Class:            "italic #0B4A9E",
        Name.Variable.Global:           "bold #0B4A9E",
        Name.Variable.Instance:         "italic #0B4A9E",
        Name.Variable.Magic:            "italic #0B4A9E",

        # ── Literals ────────────────────────────────────────────────────
        String:                         "#A31515",          # distinct dark red (standard VS Code)
        String.Affix:                   "#0550AE",
        String.Char:                    "#A31515",
        String.Doc:                     "italic #3E7A3E",
        String.Double:                  "#A31515",
        String.Escape:                  "bold #B34700",
        String.Heredoc:                 "#A31515",
        String.Interpol:                "#0550AE",
        String.Regex:                   "#8A1F4E",
        String.Single:                  "#A31515",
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