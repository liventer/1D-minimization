"""Формирование восьми таблиц приложения А по каталогу тестовых задач."""
import ast
from fractions import Fraction
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def number(x):
    """Записывает эталонное число в точном виде, по возможности в виде простой дроби."""
    if x == -2 - math.sin(2):
        return "-2-sin 2"
    if x < 0:
        return "-" + number(-x)
    if x == 0:
        return "0"
    if x == math.sqrt(2):
        return "sqrt(2)"
    if x == math.exp(-1):
        return "e^(-1)"
    if x == math.log(2):
        return "ln 2"
    ratio = Fraction(x / math.pi).limit_denominator(4)
    if float(ratio) * math.pi == x:
        return (("" if ratio.numerator == 1 else str(ratio.numerator)) + "pi" +
                ("" if ratio.denominator == 1 else "⁄" + str(ratio.denominator)))
    k = round(math.log10(x))
    if abs(k) >= 3 and x == 10.**k:
        return f"10^({k})"
    f = Fraction(x).limit_denominator(12)
    if float(f) != x:
        raise ValueError(f"No exact representation defined for {x}")
    return str(f).replace("/", "⁄")


def formula(node, parent=0):
    if isinstance(node, ast.Name) and node.id == "t":
        return "t"
    if isinstance(node, ast.Constant):
        return number(node.value)
    if isinstance(node, ast.Call):
        name = {"log1p": "L", "expm1": "E", "atan": "A", "log": "ln",
                "asinh": 'op("arsinh")'}.get(node.func.id, node.func.id)
        return name + "(" + formula(node.args[0]) + ")"
    if isinstance(node, ast.UnaryOp):
        return "-" + formula(node.operand, 2)
    if not isinstance(node, ast.BinOp):
        raise ValueError(ast.dump(node))
    left, right = node.left, node.right
    if isinstance(node.op, ast.Pow):
        if isinstance(right, ast.Constant) and right.value == .5:
            return f"sqrt({formula(left)})"
        return f"{formula(left,3)}^({formula(right)})"
    if isinstance(node.op, ast.Div):
        return f"frac({formula(left)}, {formula(right)})"
    if isinstance(node.op, ast.Mult):
        if isinstance(right, ast.Name) and right.id == "t":
            if isinstance(left, ast.Name) and left.id == "t":
                return "t^2"
            if (isinstance(left, ast.UnaryOp) and isinstance(left.op, ast.USub)
                    and isinstance(left.operand, ast.Name) and left.operand.id == "t"):
                return "-t^2"
            if (isinstance(left, ast.BinOp) and isinstance(left.op, ast.Mult) and
                    isinstance(left.right, ast.Name) and left.right.id == "t"):
                return formula(left.left, 2) + " t^2"
        text = f"{formula(left,2)} {formula(right,2)}"
        return f"({text})" if parent > 2 else text
    minus = isinstance(node.op, ast.Sub)
    text = formula(left, 1) + ("-" if minus else "+") + formula(right, 2 if minus else 1)
    return f"({text})" if parent > 1 else text


def segment(seq):
    return "[" + ";".join(number(v) for v in seq) + "]"


def math_cell(s):
    return "[$" + s + "$]"


NAMES = {
    "pilot": "Отбор", "polynomial": "Полином", "flat": "Вырождение",
    "skew": "Асимметрия", "rational": "Дробь", "exp": "Экспонента",
    "log": "Логарифм", "hyperbolic": "Гиперболич.", "trig": "Тригонометр.",
    "inverse": "Обратные", "narrow": "Узкая впадина",
    "asymmetric": "Асимметрия", "kink": "Излом",
}


def row(case, i):
    eq = formula(ast.parse(case["f"], mode="eval").body)
    cells = ["[" + case["id"] + "]"]
    if i < 7:
        assert case["roots"] == [0] and case["optimum"] == 0
        cells += ["[" + NAMES[case["group"]] + "]", math_cell(eq),
                  math_cell(number(case["shift"])), math_cell(segment(case["interval"]))]
    else:
        assert case["shift"] == 0
        roots = case["roots"]
        root = (segment(roots[0]) if isinstance(roots[0], list)
                else ";".join(number(x) for x in roots))
        value = number(case["optimum"])
        cells += [math_cell(eq), math_cell(segment(case["interval"])),
                  math_cell(root), math_cell(value)]
    return "    " + ", ".join(cells) + ","


def build():
    cases = json.loads((ROOT / "framework/research/catalogue.json").read_text(encoding="utf-8"))
    assert len(cases) == 176
    assert all(r["id"] == f"T{i:03}" for i, r in enumerate(cases, 1))
    titles = ["Предварительный отбор и полиномы", "Плоские минимумы, асимметрия и дроби",
              "Дроби, экспоненты и логарифмы", "Логарифмы, гиперболические и тригонометрические функции",
              "Тригонометрические и обратные функции, узкие впадины",
              "Узкие впадины, асимметрия и изломы", "Граничные решения, масштаб и плато",
              "Несколько минимумов и изолирующие отрезки"]
    lines = ["// Таблицы сформированы скриптом framework/scripts/appendix.py."]
    for i, title in enumerate(titles, 1):
        lo = 22*(i-1) if i < 8 else 150
        hi = 22*i if i < 7 else (150 if i == 7 else 176)
        columns = ("14mm, 31mm, 1fr, 15mm, 30mm" if i < 7
                   else ("14mm, 1fr, 25mm, 33mm, 24mm" if i == 7
                         else "14mm, 1fr, 31mm, 34mm, 17mm"))
        head = ("[Код], [Группа], [Функция], [$c$], [Отрезок $t$]" if i < 7 else
                "[Код], [Функция], [Отрезок $x$], [$X_*$], [$f_*$]")
        y = "2.7mm" if i < 7 else ("3.5mm" if i == 7 else "2.35mm")
        fontsize = "11pt" if i < 8 else "10.5pt"
        lines += [
            "#pagebreak(weak: true)",
            "#[",
            "  #set par(first-line-indent: 0pt, justify: false, leading: .42em)",
            f"  #align(left)[Таблица А.{i} — {title}]",
            f"  #set text(size: {fontsize})",
            "  #set par(leading: .2em)",
            "  #table(",
            f"    columns: ({columns}), align: center + horizon,",
            f"    stroke: .45pt, inset: (x: 1mm, y: {y}),",
            "    fill: (_, y) => if y == 0 { luma(241) },",
            f"    table.header({head}),"]
        lines += [row(c, i) for c in cases[lo:hi]]
        lines += ["  )"]
        if i < 7:
            lines += ["  Во всех строках $t=x-c$, $x_*=c$, $f_*=0$. Для перехода к $x$ прибавляют $c$ к обеим границам.",
                      "", "  $L(z)=ln(1+z)$, $E(z)=e^z-1$, $A(z)=arctan z$."]
        elif i == 7:
            lines += ["  Здесь $t=x$. Квадратные скобки в столбце $X_*$ обозначают целый отрезок решений.",
                      "", "  $L(z)=ln(1+z)$, $E(z)=e^z-1$, $A(z)=arctan z$."]
        else:
            lines += ["  Здесь $t=x$. В столбце $X_*$ перечислены все глобальные решения на указанном отрезке."]
        lines.append("]")
    (ROOT / "report/src/catalogue.typ").write_text("\n".join(lines)+"\n", encoding="utf-8", newline="\n")

if __name__ == "__main__":
    build()
