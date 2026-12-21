"""Prueba las cuatro opciones en una carpeta temporal sin tocar la copia original."""

from collections import Counter
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
import re
import sys

PROYECTO = Path(__file__).resolve().parents[1]
ENTRADA = "CS210_Project_Three_Input_File.txt"


def ejecutar(programa, carpeta, teclas):
    return run([str(programa)], cwd=carpeta, input=teclas, capture_output=True,
               encoding="utf-8", timeout=10)


def verificar(programa):
    texto = (PROYECTO / ENTRADA).read_text(encoding="utf-8-sig")
    conteo = Counter(palabra.capitalize() for palabra in texto.split())
    esperado = sorted(conteo.items())

    with TemporaryDirectory() as directorio:
        carpeta = Path(directorio)
        archivo = carpeta / ENTRADA
        copia = carpeta / "frequency.dat"
        archivo.write_text(texto, encoding="utf-8")

        # Incluso si se elige salir de inmediato, la copia debe estar completa.
        inicio = ejecutar(programa, carpeta, "4\n")
        assert inicio.returncode == 0, inicio.stderr
        assert "Programa finalizado." in inicio.stdout
        respaldo = copia.read_text(encoding="utf-8")
        assert respaldo.splitlines() == [f"{p} {n}" for p, n in esperado]

        # Se consulta cada producto en minúsculas y uno que no existe.
        teclas = "".join(f"1\n{p.lower()}\n" for p, _ in esperado)
        prueba = ejecutar(programa, carpeta, teclas + "1\nInexistente\n2\n3\n4\n")
        assert prueba.returncode == 0, prueba.stderr
        consultas = re.findall(r"Frecuencia: (\d+)", prueba.stdout)
        assert [int(n) for n in consultas] == [n for _, n in esperado] + [0]

        filas = re.findall(r"^([A-Za-z]+) +(\d+)$", prueba.stdout, re.MULTILINE)
        barras = re.findall(r"^([A-Za-z]+) +(\*+)$", prueba.stdout, re.MULTILINE)
        assert [(p, int(n)) for p, n in filas] == esperado
        assert [(p, len(barra)) for p, barra in barras] == esperado

        # Una opción mal escrita no debe activar por accidente otra operación.
        invalida = ejecutar(programa, carpeta, "5\n2abc\n1\n\n  PeAs  \n4\n")
        assert invalida.stdout.count("Opción no válida") == 2
        assert "Escribe un solo producto" in invalida.stdout
        assert f"Frecuencia: {conteo['Peas']}\n" in invalida.stdout

        # Un archivo vacío o ausente no debe borrar el último respaldo.
        archivo.write_text("", encoding="utf-8")
        assert ejecutar(programa, carpeta, "").returncode != 0
        assert copia.read_text(encoding="utf-8") == respaldo
        archivo.unlink()
        assert ejecutar(programa, carpeta, "").returncode != 0
        assert copia.read_text(encoding="utf-8") == respaldo

    print(f"Pruebas superadas. {sum(conteo.values())} compras y {len(conteo)} productos.")


if __name__ == "__main__":
    ruta = Path(sys.argv[1]) if len(sys.argv) > 1 else PROYECTO / "bin/x64/Release/CornerGrocer.exe"
    if not ruta.is_file():
        sys.exit("Compila el proyecto en Release x64 o indica la ruta del ejecutable.")
    verificar(ruta.resolve())
