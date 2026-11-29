# Configuration Sphinx du site du projet (ADR-0026).
# Source : doc/ ; site produit par : sphinx-build -W -b html doc build/site
# Le site Doxygen (doxygen doc/Doxyfile, lancé avant) est copié tel quel dans /api/.

project = "Velaryon"
author = "Velaryon"
language = "en"

html_theme = "furo"
html_title = "Velaryon — MVVM PoC, C++20 / Qt 6"

# Copie le contenu de build/doxygen (le dossier api/) à la racine du site.
html_extra_path = ["../build/doxygen"]

# Pas encore de doc rédigée : seule index.rst est lue. Les ADR (Markdown) et le C3
# fait main seront intégrés avec la documentation complète.
exclude_patterns = ["adr", "architecture"]
