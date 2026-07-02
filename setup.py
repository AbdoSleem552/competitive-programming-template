from setuptools import setup, find_packages

setup(
    name="cp-pygments-styles",
    version="1.0.0",
    description="Custom Pygments styles for competitive-programming-template",
    packages=find_packages(),
    entry_points={
        "pygments.styles": [
            "cp-github-light   = pygments_styles.cp_github_light:CpGithubLightStyle",
            "cp-one-dark       = pygments_styles.cp_one_dark:CpOneDarkStyle",
            "cp-modern-light   = pygments_styles.cp_modern_light:CpModernLightStyle",
            "cp-monokai        = pygments_styles.cp_monokai:CpMonokaiStyle",
            "cp-solarized-light = pygments_styles.cp_solarized_light:CpSolarizedLightStyle",
        ],
        "pygments.lexers": [
            "cp-cpp = pygments_styles.cp_cpp_lexer:CpCppLexer",
        ],
    },
)
