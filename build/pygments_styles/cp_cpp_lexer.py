"""
Custom C++ Lexer — Extends the default Pygments CppLexer with better
semantic token classification for competitive-programming code:

  * STL container/utility types  →  Name.Builtin   (vector, string, map, …)
  * Function definitions         →  Name.Function  (name followed by '(')
"""
import re
from pygments.lexer import bygroups, inherit
from pygments.lexers.c_cpp import CppLexer
from pygments.token import (
    Keyword, Name, Punctuation, Text, Whitespace
)

# ── Comprehensive list of STL / competitive-programming types ───────
_STL_TYPES = (
    # Containers
    'vector', 'deque', 'list', 'forward_list',
    'array', 'valarray',
    'set', 'multiset', 'unordered_set', 'unordered_multiset',
    'map', 'multimap', 'unordered_map', 'unordered_multimap',
    'stack', 'queue', 'priority_queue',
    'bitset', 'span',
    # Strings
    'string', 'wstring', 'string_view',
    'u8string', 'u16string', 'u32string',
    # Pairs / tuples
    'pair', 'tuple',
    # Smart pointers
    'unique_ptr', 'shared_ptr', 'weak_ptr',
    # Utilities
    'optional', 'variant', 'any',
    'function', 'reference_wrapper',
    # Iterators / ranges
    'iterator', 'reverse_iterator',
    'istream_iterator', 'ostream_iterator',
    # I/O
    'istream', 'ostream', 'iostream',
    'ifstream', 'ofstream', 'fstream',
    'istringstream', 'ostringstream', 'stringstream',
    # Numeric
    'complex',
    # Type traits / meta (commonly seen in CP)
    'numeric_limits',
    # Other commonly used
    'regex', 'smatch', 'cmatch',
    # Competitive programming common type aliases
    'll', 'ld', 'vi', 'vii', 'pii', 'pll',
)

_CONTROL_KEYWORDS = (
    'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'default',
    'break', 'continue', 'return', 'goto', 'try', 'catch', 'throw'
)


class CpCppLexer(CppLexer):
    """
    Extended C++ lexer with richer token classification.

    Registered as ``cp-cpp`` so it can be selected in minted via
    ``minted language=cp-cpp``.
    """
    name = 'CP C++'
    aliases = ['cp-cpp']
    filenames = []   # don't steal default *.cpp association

    # Build a single alternation pattern for all STL type names
    _stl_pattern = r'\b(' + '|'.join(re.escape(t) for t in _STL_TYPES) + r')\b'
    _control_pattern = r'\b(' + '|'.join(re.escape(t) for t in _CONTROL_KEYWORDS) + r')\b'

    # Prepend our rules so they match BEFORE the generic Name rule
    tokens = {
        'statements': [
            # ── Control flow → Keyword.Control ──────────────────────────
            (_control_pattern, Keyword.Control),

            # ── STL types → Name.Class ────────────────────────────────
            (_stl_pattern, Name.Class),

            # ── Function definition/call: name (2+ chars) before '(' ─────
            # Single-letter names like p(n) are variables, not functions
            (r'([a-zA-Z_]\w+)(\s*)(\()',
             bygroups(Name.Function, Text.Whitespace, Punctuation)),

            inherit,   # fall through to all default CppLexer rules
        ],
    }

    def get_tokens_unprocessed(self, text, stack=('root',)):
        tokens = list(super().get_tokens_unprocessed(text, stack))
        
        from pygments.token import Token
        depth = 0
        
        for i in range(len(tokens)):
            index, token, value = tokens[i]
            
            # Bracket coloring logic
            if token is Punctuation:
                if value in ('{', '(', '['):
                    level = depth % 3
                    depth += 1
                    yield index, getattr(Token.Punctuation, f"Bracket{level}"), value
                    continue
                elif value in ('}', ')', ']'):
                    depth = max(0, depth - 1)
                    level = depth % 3
                    yield index, getattr(Token.Punctuation, f"Bracket{level}"), value
                    continue

            # Map control flow keywords correctly
            if token in Keyword and value in _CONTROL_KEYWORDS:
                yield index, Keyword.Control, value
                continue
                
            # If it's a generic Name, check what follows it
            if token is Name:
                # look ahead for '('
                j = i + 1
                while j < len(tokens) and tokens[j][1] in (Text, Whitespace, Text.Whitespace):
                    j += 1
                if j < len(tokens):
                    next_token, next_value = tokens[j][1], tokens[j][2]
                    if next_token is Punctuation and next_value == '(':
                        yield index, Name.Function, value
                        continue
                        
            yield index, token, value
