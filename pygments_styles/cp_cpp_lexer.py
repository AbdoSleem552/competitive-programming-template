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
    Keyword, Name, Punctuation, Text,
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

    # Prepend our rules so they match BEFORE the generic Name rule
    tokens = {
        'statements': [
            # ── STL types → Keyword.Type ────────────────────────────────
            (_stl_pattern, Keyword.Type),

            # ── Function definition/call: name (2+ chars) before '(' ─────
            # Single-letter names like p(n) are variables, not functions
            (r'([a-zA-Z_]\w+)(\s*)(\()',
             bygroups(Name.Function, Text.Whitespace, Punctuation)),

            inherit,   # fall through to all default CppLexer rules
        ],
    }
