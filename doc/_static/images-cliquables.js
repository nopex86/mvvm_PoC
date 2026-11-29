// Rend cliquables les images des pages (diagrammes, captures) : un clic ouvre l'image
// en pleine taille dans un nouvel onglet (ADR-0028). Les extensions PlantUML et Graphviz
// n'ont pas d'option pour ajouter ce lien.
document.addEventListener("DOMContentLoaded", () => {
  document.querySelectorAll("article img, article object.graphviz").forEach((image) => {
    if (image.closest("a")) {
      return; // déjà dans un lien
    }
    const lien = document.createElement("a");
    lien.href = image.tagName === "OBJECT" ? image.data : image.src;
    lien.target = "_blank";
    lien.rel = "noopener";
    lien.title = "Ouvrir en pleine taille";
    lien.className = "image-cliquable";
    image.replaceWith(lien);
    lien.appendChild(image);
  });
});
