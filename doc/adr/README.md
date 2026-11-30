# Architecture Decision Records

Une décision par fichier ; une décision qui change est remplacée par un nouvel ADR (voir ADR-0001).

| ADR | Titre | Statut |
|---|---|---|
| [0001](0001-consigner-les-decisions-dans-des-adr.md) | Consigner les décisions dans des ADR | Acceptée |
| [0002](0002-conventions-des-diagrammes-plantuml.md) | Conventions des diagrammes PlantUML | Acceptée, remplacée en partie par 0017 |
| [0003](0003-namespaces-interfaces-et-nommage.md) | Namespaces, namespaces d'interface et nommage | Acceptée, remplacée en partie par 0017 |
| [0004](0004-result-pour-les-erreurs-bool-pour-les-verifications.md) | core::Result pour les erreurs, bool pour les vérifications | Acceptée |
| [0005](0005-fenetre-de-logique-par-pages-et-fabriques.md) | Fenêtre de logique : pages construites par des fabriques | Acceptée |
| [0006](0006-ilogicwidget-et-capacites.md) | ILogicWidget et capacités des afficheurs | Acceptée |
| [0007](0007-afficheurs-du-plan-et-fabriques.md) | Afficheurs du plan : item générique et fabriques | Acceptée |
| [0008](0008-plan-viewmodel-et-plan-window.md) | PlanViewModel, sauvegarde et PlanWindow | Acceptée |
| [0009](0009-interfaces-de-donnees-et-lecture-asynchrone.md) | Interfaces de données et lecture asynchrone | Acceptée |
| [0010](0010-simulation-du-banc.md) | Simulation du banc d'essai | Acceptée |
| [0011](0011-interfaces-de-parametrage-des-afficheurs.md) | Interfaces de paramétrage des afficheurs (data_reader_interface) | Acceptée |
| [0012](0012-widget-de-controle-de-vanne.md) | Widget de contrôle de vanne | Acceptée, remplacée en partie par ADR-0018 |
| [0013](0013-build-presets-et-bibliotheque-core.md) | Build : presets, bibliothèque Core et tests | Acceptée |
| [0014](0014-documentation-generee.md) | Documentation générée depuis le code (cible docs) | Acceptée |
| [0015](0015-workflow-de-documentation-vise.md) | Workflow de documentation visé | Proposée |
| [0016](0016-decoupage-en-composants-cmake.md) | Découpage en composants CMake | Acceptée |
| [0017](0017-namespace-egal-composant.md) | Namespace = composant, arborescence par composant | Acceptée |
| [0018](0018-facades-d-assemblage.md) | Façades d'assemblage et registre en composant d'interface | Acceptée |
| [0019](0019-garde-fous-d-architecture.md) | Garde-fous d'architecture et démos des composants d'IHM | Acceptée, remplacée en partie par ADR-0020 et ADR-0021 |
| [0020](0020-diagrammes-generes-depuis-le-code.md) | Diagrammes générés depuis le code, doc/ archivé, pas de scripts maison | Acceptée, remplacée en partie par ADR-0021, ADR-0025 et ADR-0027 |
| [0021](0021-retrait-de-la-verification-des-en-tetes.md) | Retrait de la vérification automatique des en-têtes | Acceptée, remplacée en partie par ADR-0023 |
| [0022](0022-diagrammes-par-composant.md) | Diagrammes générés par composant, à partir de modèles | Acceptée, remplacée en partie par ADR-0023 |
| [0023](0023-controle-des-en-tetes-par-composant.md) | Contrôle des en-têtes publics par composant (modèle « headersclean » de Qt) | Acceptée |
| [0024](0024-ownership-inter-composants-et-graphe-reduit.md) | Ownership vers les autres composants et graphe des composants réduit | Acceptée, remplacée en partie par ADR-0031 |
| [0025](0025-organisation-du-depot.md) | Organisation du dépôt, emplacement des ADR et synchronisation du C3 | Acceptée, remplacée en partie par ADR-0027, ADR-0031 et ADR-0032 |
| [0026](0026-site-sphinx-et-doxygen-sur-github-pages.md) | Site du projet : Sphinx et Doxygen liés, générés sur GitHub | Acceptée, remplacée en partie par ADR-0027 |
| [0027](0027-documentation-redigee-et-diagrammes-dessines-par-le-site.md) | Documentation rédigée, diagrammes dessinés par le site | Acceptée |
| [0028](0028-images-cliquables-sur-le-site.md) | Images cliquables sur le site | Acceptée |
| [0029](0029-initialisation-par-accolades.md) | Initialisation par accolades | Acceptée |
| [0030](0030-extraits-de-code-dans-la-documentation.md) | Extraits de code dans la documentation | Acceptée |
| [0031](0031-c3-sans-reduction-transitive.md) | C3 sans réduction transitive | Acceptée |
| [0032](0032-c3-fait-main-en-deux-vues.md) | C3 fait main en deux vues, avec légende | Acceptée |
| [0033](0033-types-explicites-plutot-qu-auto.md) | Types explicites plutôt qu'`auto` | Acceptée |
