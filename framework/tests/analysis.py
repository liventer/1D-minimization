"""Проверка анализа коротких серий запусков программы на C++ средствами стандартной библиотеки."""
import csv
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET
from pathlib import Path

script = Path(__file__).resolve().parents[1] / "scripts" / "analyse.py"
sample = Path(sys.argv[1])


def analyse(folder):
    subprocess.run([sys.executable, str(script), str(folder)], check=True)
    for name in ("success.svg", "cost.svg", "trajectory.svg"):
        ET.parse(folder / name)
    with (folder / "budget.csv").open(newline="", encoding="utf-8") as f:
        if len(list(csv.DictReader(f))) != 5 * 17:
            raise ValueError("incomplete operation profiles")


with tempfile.TemporaryDirectory() as temp:
    folder = Path(temp)
    for name in ("results.csv", "selection.csv", "pilot.csv", "protocol.json"):
        shutil.copyfile(sample / name, folder / name)
    analyse(folder)
    with (folder / "results.csv").open(newline="", encoding="utf-8") as f:
        runs = list(csv.DictReader(f))
    # Задаём доли успехов 0 и 100 %, чтобы проверить шкалы графиков и обработку отсутствующих медиан.
    for success in ("1", "0"):
        with (folder / "results.csv").open("w", newline="", encoding="utf-8") as f:
            writer = csv.DictWriter(f, fieldnames=list(runs[0]))
            writer.writeheader()
            for row in runs:
                writer.writerow(dict(row, success=success, first_ops="0" if success=="1" else ""))
        analyse(folder)
        with (folder / "paired.csv").open(newline="", encoding="utf-8") as f:
            paired = csv.DictReader(f)
            if not paired.fieldnames or len(list(paired)) != (5 if success == "1" else 0):
                raise ValueError("invalid paired summary")
