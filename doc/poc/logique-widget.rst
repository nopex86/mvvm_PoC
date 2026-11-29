Comment implémenter la logique d'un afficheur ?
================================================================

La question
------------------------------------------------

Chaque afficheur a une **logique paramétrable** : les canaux qu'il lit, les couleurs
de ses états, les commandes qu'il envoie, les états de l'essai qui le bloquent. Les
afficheurs n'ont pas tous la même logique : une jauge lit une mesure, mais n'envoie
pas de commande. La fenêtre de paramétrage doit s'adapter à chaque afficheur sans le
connaître, et l'opérateur doit pouvoir annuler ses modifications.

La réponse du PoC
------------------------------------------------

La logique d'un afficheur est découpée en **capacités**, une interface par aspect
paramétrable. Le View-Model d'un afficheur implémente les capacités qu'il offre.
La fenêtre de logique est faite de **pages**, une par capacité, et chaque page vérifie
elle-même que l'afficheur a la capacité qu'elle paramètre.

Une interface marqueur et des capacités
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:api:`ILogicWidget <velaryon::logic_widget_interface::ILogicWidget>` n'a aucun
membre : elle dit seulement « cet afficheur est paramétrable ». Le plan s'en sert
pour savoir si le double-clic et l'entrée « Paramétrer » ont un sens ; la fenêtre de
logique n'accepte que les objets qui l'implémentent.

.. literalinclude:: ../../components/logic_widget_interface/include/velaryon/logic_widget_interface/ILogicWidget.hpp
   :language: cpp
   :caption: logic_widget_interface/ILogicWidget.hpp
   :start-at: class ILogicWidget {
   :end-before: } // namespace

Les capacités sont les interfaces de ``data_reader_interface`` :

- :api:`IStateChannelReader <velaryon::data_reader_interface::state_data_reader::IStateChannelReader>` :
  canaux d'état lus et couleur de chaque état ;
- :api:`ITelemetryChannelReader <velaryon::data_reader_interface::telemetry_data_reader::ITelemetryChannelReader>` :
  canaux de télémétrie lus et leur arrondi ;
- :api:`ICommandEmitter <velaryon::data_reader_interface::state_data_reader::ICommandEmitter>` :
  commandes envoyées ;
- :api:`IStateDisplay <velaryon::data_reader_interface::state_data_reader::IStateDisplay>` :
  états qui modifient l'affichage (ici, ceux qui bloquent l'afficheur).

Chacune est une paire de *getters* et de *setters* : le getter renvoie la liste
fixée par l'afficheur, le setter met à jour l'entrée de même clé et renvoie une
erreur si elle n'existe pas. Une page ne peut donc pas créer d'entrée que
l'afficheur ne sait pas traiter.

.. literalinclude:: ../../components/data_reader_interface/include/velaryon/data_reader_interface/state_data_reader/IStateChannelReader.hpp
   :language: cpp
   :caption: data_reader_interface/state_data_reader/IStateChannelReader.hpp
   :start-at: class IStateChannelReader {
   :end-before: protected:

Le View-Model de l'afficheur de vanne implémente les quatre :

.. literalinclude:: ../../components/valve_control_widget/include/velaryon/valve_control_widget/ValveControlWidgetViewModel.hpp
   :language: cpp
   :caption: valve_control_widget/ValveControlWidgetViewModel.hpp
   :start-at: class ValveControlWidgetViewModel : public QObject,
   :end-before: Q_OBJECT

Des pages construites par des fabriques
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

La fenêtre de logique reçoit une liste de fabriques de pages
(:api:`IPageViewModelFactory <velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory>`).
Chaque fabrique répond d'abord à une simple question : sa page s'applique-t-elle à
cet afficheur ?

.. literalinclude:: ../../components/logic_pages/src/state_channel_page/StateChannelsPageViewModelFactory.cpp
   :language: cpp
   :caption: logic_pages/state_channel_page/StateChannelsPageViewModelFactory.cpp
   :start-at: bool StateChannelsPageViewModelFactory::isRelevantFor(
   :end-before: Result<QPointer<BasePageViewModel>, QString>

Le View-Model de la fenêtre
(:api:`WidgetLogicDialogViewModel <velaryon::widget_logic_dialog::WidgetLogicDialogViewModel>`)
ne construit que les pages pertinentes :

.. literalinclude:: ../../components/widget_logic_dialog/src/WidgetLogicDialogViewModel.cpp
   :language: cpp
   :caption: widget_logic_dialog/WidgetLogicDialogViewModel.cpp
   :start-at: for (const auto& factory : m_pageFactoryList) {
   :end-before: m_pagesBuilt = true;
   :dedent: 8

.. uml:: sequences/ouverture-fenetre-logique.puml
   :caption: Ouverture de la fenêtre de logique (une seule fabrique montrée)

La fenêtre ne connaît ni l'afficheur de vanne, ni les pages concrètes : un afficheur
qui n'implémenterait que ``ITelemetryChannelReader`` n'aurait que la page
« Telemetry Ch », sans une ligne de code de plus dans la fenêtre.

Une copie locale, appliquée à la demande
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

À sa construction, chaque page lit les paramètres de l'afficheur par les getters et
en garde une **copie**. L'opérateur modifie cette copie ; rien n'atteint l'afficheur
avant « Appliquer » ou « OK ». « Annuler » détruit simplement les pages et leurs
copies.

« Appliquer » demande à chaque page de recopier ses paramètres dans l'afficheur, et
s'arrête à la première erreur, préfixée du titre de la page :

.. literalinclude:: ../../components/widget_logic_dialog/src/WidgetLogicDialogViewModel.cpp
   :language: cpp
   :caption: widget_logic_dialog/WidgetLogicDialogViewModel.cpp
   :start-at: WidgetLogicDialogViewModel::applyAll()
   :end-before: } // namespace

.. literalinclude:: ../../components/logic_pages/src/state_channel_page/StateChannelsPageViewModel.cpp
   :language: cpp
   :caption: logic_pages/state_channel_page/StateChannelsPageViewModel.cpp
   :start-at: Result<bool, QString> StateChannelsPageViewModel::apply()
   :end-before: } // namespace

.. uml:: sequences/application-fenetre-logique.puml
   :caption: « Appliquer » sur la page « State Ch »

Compromis
------------------------------------------------

- **Le test de capacité est un** ``dynamic_cast`` : simple et local à chaque
  fabrique, mais vérifié à l'exécution seulement. Une page qui demande une capacité
  mal orthographiée n'apparaît jamais, sans erreur.
- **Pas de transaction** : si la deuxième page échoue, la première a déjà été
  appliquée. Pour le PoC, l'opérateur voit l'erreur et corrige ; une vraie
  annulation demanderait de sauvegarder l'état de l'afficheur avant d'appliquer.
- **La page garde un pointeur observé** (``QPointer``) vers l'afficheur : si
  l'afficheur est supprimé du plan pendant que la fenêtre est ouverte, la page le
  détecte et renvoie une erreur au lieu de planter.
- **Les capacités sont figées par l'afficheur** : une page ne peut que modifier les
  entrées existantes. C'est voulu (l'afficheur sait ce qu'il sait traiter), mais un
  afficheur à nombre de canaux variable demandera d'étendre les interfaces.

Décisions liées : :doc:`../adr/0005-fenetre-de-logique-par-pages-et-fabriques`,
:doc:`../adr/0006-ilogicwidget-et-capacites`,
:doc:`../adr/0011-interfaces-de-parametrage-des-afficheurs`.
