#import "sources.typ": sources, source-list
#let title = "Сравнительное исследование численных методов одномерной минимизации"
#set document(title: title, date: none)
#set page(
  paper: "a4",
  margin: (left: 30mm, right: 15mm, top: 23.6mm, bottom: 20mm),
  footer: context {
    if counter(page).get().first() > 1 {
      align(center, text(size: 12pt, counter(page).display("1")))
    }
  },
  footer-descent: 50%,
)
#set text(lang: "ru", font: ("Times New Roman", "Libertinus Serif"), size: 13.5pt,
          hyphenate: true, top-edge: "cap-height", bottom-edge: "baseline")
#set par(justify: true, leading: .725em, spacing: .725em,
         first-line-indent: (amount: 12.5mm, all: true))
#set math.equation(numbering: "(1)", number-align: right + horizon)
#show math.equation: set text(font: ("Cambria Math", "New Computer Modern Math"), size: .95em)
#show math.equation.where(block: true): set block(above: 1.05em, below: 1.05em)
#set list(marker: [—], indent: 12.5mm, body-indent: .5em)
#set enum(numbering: "1)", indent: 12.5mm, body-indent: .5em)
#show list: set par(first-line-indent: 0pt)
#show enum: set par(first-line-indent: 0pt)
#show raw: set text(size: 12pt, font: ("Consolas", "DejaVu Sans Mono"))
#show figure: set par(first-line-indent: 0pt, justify: false, leading: .55em)
#show figure.where(kind: table): set figure.caption(position: top)
#show figure.where(kind: table): set align(left)
#set figure.caption(separator: [ — ])
#show figure.where(kind: image): set figure(supplement: [Рисунок])
#show figure.caption: set text(size: 12pt)
#show table: set text(size: 12pt)
#show table: set par(first-line-indent: 0pt, leading: .4em, justify: false)
#set table(stroke: .5pt, inset: (x: 4pt, y: 3pt))
#set heading(numbering: "1.1")
#show strong: it => text(style: "italic", weight: "regular", it.body)
#show heading: set text(size: 14pt, weight: "bold", hyphenate: false)
#show heading: set par(justify: false, first-line-indent: 0pt, leading: .55em)
#show heading: set block(above: 1.45em, below: .95em, sticky: true, breakable: false)
#show heading.where(level: 1): it => {
  pagebreak(weak: true)
  if it.numbering == none {
    align(center, upper(it.body))
  } else {
    block(inset: (left: 12.5mm), it)
  }
}
#show heading.where(level: 2): it => block(inset: (left: 12.5mm), it)
#show heading.where(level: 3): it => block(inset: (left: 12.5mm), it)
#let unnumbered(body) = {
  set heading(numbering: none)
  body
}
#let appendix(body) = {
  set heading(numbering: none)
  show heading.where(level: 2): set heading(
    numbering: (..n) => "А." + str(n.pos().last()), outlined: true)
  show heading.where(level: 3): set heading(outlined: false)
  show heading.where(level: 1): it => {
    pagebreak(weak: true)
    align(center, {
      [ПРИЛОЖЕНИЕ А]
      v(.6em)
      text(weight: "regular")[(справочное)]
      v(.7em)
      it.body
    })
  }
  show "Приложение А. ": _ => none
  set math.equation(numbering: n => "(А." + str(n) + ")")
  counter(heading).update((1, 0))
  counter(math.equation).update(0)
  body
}
#let cover() = {
  set par(first-line-indent: 0pt, justify: false, leading: .65em)
  set align(center)
  v(1fr)
  text(size: 15pt, weight: "bold")[ОТЧЁТ]
  parbreak()
  [О НАУЧНО-ИССЛЕДОВАТЕЛЬСКОЙ РАБОТЕ]
  v(1.7em)
  text(size: 17pt, weight: "bold", hyphenate: false)[
    СРАВНИТЕЛЬНОЕ ИССЛЕДОВАНИЕ\
    ЧИСЛЕННЫХ МЕТОДОВ\
    ОДНОМЕРНОЙ МИНИМИЗАЦИИ
  ]
  v(1.45fr)
  [2026]
}

#cover()
#pagebreak()
#include "abstract.typ"
#heading(numbering: none, outlined: false)[Содержание]
#{
  set par(first-line-indent: 0pt, leading: .72em, spacing: .84em, justify: false)
  set text(size: 13pt, hyphenate: false)
  show outline.entry.where(level: 1): set block(above: 1.15em)
  show outline.entry.where(level: 1): it => context {
    if it.element.numbering != none and counter(heading).at(it.element.location()).first() == 4 {
      pagebreak()
    }
    it
  }
  show "Приложение А. ": _ => [Приложение А (справочное). ]
  outline(title: none, depth: 3, indent: 6mm)
}
#heading(numbering: none)[Перечень сокращений и обозначений]
#{
  set par(first-line-indent: 0pt, justify: false, leading: .7em)
  let entries = (
    ([GLL], [правило Гриппо, Лампарьелло и Лучиди с максимумом по окну значений]),
    ([RSW], [ослабленные сильные условия Вольфе с разными ограничениями наклона]),
    ([SW], [сильные условия Вольфе]),
    ([WW], [слабые условия Вольфе]),
    ([$C$], [полная стоимость вычислений до остановки алгоритма]),
    ([$C_A$, $C_f$, $C_g$], [затраты на работу алгоритма, вычисление функции и производной соответственно]),
    ([$d_k$], [направление спуска на итерации $k$]),
    ([$e_j$], [расстояние от выданного приближения до множества решений]),
    ([$f$], [минимизируемая функция]),
    ([$f_k$], [значение $f(x_k)$]),
    ([$f_*$], [минимальное значение функции на рассматриваемом отрезке]),
    ([$g_k$], [производная $f'(x_k)$]),
    ([$L$], [постоянная Липшица производной в разделах 1–3 или длина отрезка в разделе 4]),
    ([$N_f$, $N_g$], [числа вычислений функции и её производной]),
    ([$N_epsilon$], [число операций до первого достижения допуска по аргументу]),
    ([$S$], [критерий отбора с учётом штрафа за неудачу]),
    ([$x_k$], [принятое приближение с номером $k$]),
    ([$x_*$, $X_*$], [точка минимума и множество всех точек минимума]),
    ([$alpha_k$], [длина принятого шага]),
    ([$epsilon$], [допустимая абсолютная погрешность по аргументу]),
    ([$phi$], [ограничение целевой функции на выбранное направление]),
  )
  grid(columns: (24mm, 8mm, 1fr), row-gutter: .7em, ..entries.map(e => (e.first(), [—], e.last())).flatten())
}
#unnumbered(include "intro.typ")
#include "../../Armijo_line_search/armijo.typ"
#include "../../non_monotone_line_search/non_monotone.typ"
#include "../../Wolfe_and_Powell_line_search/wolfe.typ"
#include "../../golden_section_and_Fibonacci_search/interval.typ"
#include "protocol.typ"
#include "results.typ"
#unnumbered(include "conclusion.typ")
#heading(numbering: none)[Список использованных источников]
#source-list()
#appendix(include "appendix.typ")
