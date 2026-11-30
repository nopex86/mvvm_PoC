# Options du graphe des cibles CMake (cmake --graphviz), copiées par la cible
# « docs » dans son dossier de configuration dédié (configuré sans tests ni démos).
# Résultat : le C3 généré, composants et application seulement, avec toutes les
# dépendances déclarées (ADR-0020, ADR-0024, ADR-0031).
set(GRAPHVIZ_GRAPH_NAME "Velaryon - composants (C3 généré)")
# De haut en bas ; chaque flèche tracée seule, sans fusion (ADR-0031).
set(GRAPHVIZ_GRAPH_HEADER "node [ fontsize = \"12\" ];\nrankdir = TB;")
# Ni Qt, ni Threads, ni bibliothèques système.
set(GRAPHVIZ_EXTERNAL_LIBS FALSE)
# Ni les cibles <composant>_headers (contrôle des en-têtes, bibliothèques OBJECT).
set(GRAPHVIZ_OBJECT_LIBS FALSE)
set(GRAPHVIZ_GENERATE_PER_TARGET FALSE)
set(GRAPHVIZ_GENERATE_DEPENDERS FALSE)
