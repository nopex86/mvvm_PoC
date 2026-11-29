# Configuration Sphinx du site du projet (ADR-0026, ADR-0027).
# Source : doc/ ; site produit par : sphinx-build -W -b html doc build/site
# Le site Doxygen (doxygen doc/Doxyfile, lancé avant) est copié tel quel dans /api/.
import os

DOC_DIR = os.path.dirname(os.path.abspath(__file__))

project = "Velaryon"
author = "Velaryon"
language = "fr"

extensions = [
    "myst_parser",             # ADR en Markdown
    "sphinx.ext.graphviz",     # graphe des composants généré par CMake (.dot)
    "sphinxcontrib.plantuml",  # diagrammes PlantUML : clang-uml, C3, séquences
    "sphinxcontrib.doxylink",  # rôle :api:`Classe` vers la référence Doxygen
]

# Pages rédigées en reStructuredText, ADR en Markdown.
source_suffix = {".rst": "restructuredtext", ".md": "markdown"}
# adr/README.md : index lisible sur GitHub, remplacé dans le site par decisions.rst.
# api-mainpage.md : page d'accueil du site Doxygen.
exclude_patterns = ["adr/README.md", "api-mainpage.md", "_static"]

html_theme = "furo"
html_title = "Velaryon — PoC MVVM C++20 / Qt 6"

# Images cliquables : un clic ouvre l'image en pleine taille (ADR-0028).
html_static_path = ["_static"]
html_js_files = ["images-cliquables.js"]
html_css_files = ["images-cliquables.css"]

# Copie le contenu de build/doxygen (le dossier api/) à la racine du site.
html_extra_path = ["../build/doxygen"]

# Diagrammes dessinés à la construction du site, en SVG (seules les sources sont versionnées).
# PLANTUML : commande complète fournie par le workflow (java -jar .../plantuml.jar).
plantuml = os.environ.get("PLANTUML", "plantuml")
plantuml_output_format = "svg_img"
graphviz_output_format = "svg"

# Liens vers la référence Doxygen, à partir de son fichier .tag.
doxylink = {
    "api": (os.path.join(DOC_DIR, "..", "build", "doxygen", "api", "velaryon.tag"), "api/"),
}
