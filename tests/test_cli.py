"""Tests de bout en bout : vrais processus, fichiers temporaires, oracles manuels."""
import pathlib
import shutil
import subprocess
import tempfile

BINAIRE = pathlib.Path("bin/jeu_de_la_vie_console").resolve()
CONTROLES = 0


def executer(arguments, code):
    """Exige le code réel du processus ; un plantage est aussi un échec."""
    global CONTROLES
    resultat = subprocess.run([str(BINAIRE), *map(str, arguments)], capture_output=True, text=True)
    if resultat.returncode != code:
        raise AssertionError(f"{arguments}: {resultat.returncode}, attendu {code}\n{resultat.stderr}")
    CONTROLES += 1
    return resultat


def verifier(condition, message):
    global CONTROLES
    if not condition:
        raise AssertionError(message)
    CONTROLES += 1


with tempfile.TemporaryDirectory(prefix="poo-cli-") as temporaire:
    dossier = pathlib.Path(temporaire)
    entree = dossier / "grille avec espaces.txt"
    shutil.copyfile("grilles/oscillateur.txt", entree)
    executer(["--help"], 0)
    executer([], 1)
    erreurs = [
        ["--obstacles"], ["--obstacles", "absent", "--obstacles", "autre"], ["--torique", "--torique"], ["--inconnue"], ["--iterations"], ["--iterations", "-1"],
        ["--iterations", "2.5"], ["--iterations", "3abc"], ["--iterations", ""],
        ["--iterations", "999999999999999999999"], ["--iterations", "1", "--iterations", "2"],
        ["--console", "--graphique"], ["--console", "--console"], ["--delai", "200"],
        ["--graphique", "--delai", "19"], ["--graphique", "--delai", "5001"],
        ["--graphique", "--delai", "200", "--delai", "200"], ["--graphique"],
    ]
    for options in erreurs:
        executer([entree, *options], 1)
    sortie = dossier / "grille avec espaces_out"
    verifier(not sortie.exists(), "un argument invalide ne doit pas créer de sortie")
    executer([entree, "--iterations", "0"], 0)
    verifier(list(sortie.iterdir()) == [], "limite zéro : aucun export")
    executer([entree, "--console", "--iterations", "5"], 0)
    verifier(len(list(sortie.iterdir())) == 5, "cinq exports requis")
    verifier((sortie / "iteration_2.txt").read_text() == entree.read_text(), "oscillateur à t=2")
    avant = (sortie / "iteration_1.txt").read_bytes()
    executer([entree, "--iterations", "1"], 1)
    verifier((sortie / "iteration_1.txt").read_bytes() == avant, "préserver les sorties existantes")
    executer([dossier / "absent.txt"], 1)
    bloc = dossier / "bloc.txt"
    shutil.copyfile("grilles/bloc.txt", bloc)
    resultat = executer([bloc], 0)
    verifier("stabilité" in resultat.stdout, "cause d'arrêt stable")
    verifier(len(list((dossier / "bloc_out").iterdir())) == 1, "une transition pour un bloc")
    verifier((dossier / "bloc_out/iteration_1.txt").read_text() == bloc.read_text(), "export stable exact")
    planeur = dossier / "planeur.txt"
    shutil.copyfile("grilles/planeur.txt", planeur)
    executer([planeur, "--iterations", "4"], 0)
    attendu = ("5 10\n0 0 0 0 0 0 0 0 0 0\n0 0 0 1 0 0 0 0 0 0\n"
               "0 0 0 0 1 0 0 0 0 0\n0 0 1 1 1 0 0 0 0 0\n0 0 0 0 0 0 0 0 0 0\n")
    verifier((dossier / "planeur_out/iteration_4.txt").read_text() == attendu, "export planeur t=4 exact")

with tempfile.TemporaryDirectory(prefix="poo-torique-") as temporaire:
    dossier = pathlib.Path(temporaire)
    entree = dossier / "coins.txt"
    entree.write_text("5 5\n0 0 0 0 1\n0 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n1 0 0 0 1\n")
    executer([entree, "--torique", "--iterations", "1"], 0)
    attendu = "5 5\n1 0 0 0 1\n0 0 0 0 0\n0 0 0 0 0\n0 0 0 0 0\n1 0 0 0 1\n"
    verifier((dossier / "coins_out/iteration_1.txt").read_text() == attendu, "export torique exact")

with tempfile.TemporaryDirectory(prefix="poo-obstacles-") as temporaire:
    dossier = pathlib.Path(temporaire)
    entree = dossier / "vivante.txt"
    entree.write_text("3 3\n1 0 0\n0 0 0\n0 0 0\n")
    masque = dossier / "masque.txt"
    masque.write_text("2 3\n0 0 0\n0 0 0\n")
    executer([entree, "--obstacles", masque], 1)
    verifier(not (dossier / "vivante_out").exists(), "masque invalide : pas de sortie")
    masque.write_text("3 3\n1 0 0\n0 1 0\n0 0 0\n")
    executer([entree, "--obstacles", dossier / "absent.txt"], 1)
    resultat = executer([entree, "--obstacles", masque, "--torique", "--iterations", "5"], 0)
    verifier("stabilité" in resultat.stdout, "obstacle vivant stable en console torique")
    verifier((dossier / "vivante_out/iteration_1.txt").read_text() == entree.read_text(), "export reste binaire sans masque")
    verifier(len(list((dossier / "vivante_out").iterdir())) == 1, "une seule transition stable avec obstacles")
    verifier(masque.read_text() == "3 3\n1 0 0\n0 1 0\n0 0 0\n", "masque source preserve")

print(f"{CONTROLES} contrôles CLI, 0 échec")
