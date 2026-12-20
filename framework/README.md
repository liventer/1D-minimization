# Фреймворк экспериментов

Программа `study` отбирает правила выбора шага, запускает контрольную серию и сохраняет протокол, результаты и траектории в CSV и JSON. Все команды ниже выполняются **из корня репозитория**, рядом с [CMakeLists.txt](../CMakeLists.txt).

## Сборка и запуск

Нужны CMake 3.20 или новее и компилятор C++20. Готовый [каталог функций и производных](src/catalogue.cpp) входит в исходный код. Если установлен Python 3.10 или новее, CTest дополнительно проверит анализ короткой серии.

### Windows, Visual Studio

В Developer PowerShell с установленными компонентами C++ и Windows SDK выполните

```powershell
cmake -S . -B build
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
.\build\Release\study.exe --out run
```

### Linux, GCC или Clang

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
./build/study --out run
```

### Параметры эксперимента

| Параметр | По умолчанию | Назначение |
|---|---|---|
| `--out` | `results` | Каталог для новой серии |
| `--eps` | `1e-2,1e-4,1e-6,1e-8,1e-10,1e-12` | Допуски по аргументу |
| `--starts` | `0.19,0.81` | Доли исходного отрезка для старта методов спуска |
| `--budget` | `100000` | Предельное число операций на один запуск |

Для короткой серии оставьте один допуск, например `--out quick --eps 1e-6`. Программа заново проводит отбор при каждом запуске. Интервальным методам стартовая точка не нужна. Список параметров выводится по `--help`.

При повторном запуске в том же каталоге файлы серии перезаписываются. Сохраняйте новые расчёты отдельно от [данных отчёта](../report/results/). Для сборки и журналов полной серии оставьте не менее 500 МБ свободного места.

## Проверка и анализ

Для анализа нужен Python 3.10 или новее. Скрипты принимают тот же каталог, что и `study --out`.

```sh
python -m pip install -r framework/requirements.txt
python framework/scripts/audit.py run
python framework/scripts/analyse.py run
```

[Аудит](scripts/audit.py) проверяет аналитические решения, отбор вариантов, траектории, счётчики вызовов и операций. Он пересчитывает ошибки с точностью 95 десятичных знаков и записывает `accuracy.csv` и `audit.json`. [Анализ](scripts/analyse.py) формирует сводные таблицы и три графика SVG.

Чтобы проверить опубликованную серию без перезаписи файлов, выполните

```sh
python framework/scripts/audit.py report/results --check
```

## Воспроизведение исследования

После установки зависимостей одна команда выполняет сборку, тесты, эксперимент, проверку, анализ и вёрстку PDF.

```sh
python framework/scripts/reproduce.py
```

При наличии uv можно запустить весь цикл в отдельном окружении одной командой.

```sh
uv run --python 3.12 --with-requirements framework/requirements.txt python framework/scripts/reproduce.py
```

Для конфигурации из отчёта на Windows x64 установите Zig 0.14.1 и Ninja, добавьте их в `PATH` и запустите `python framework/scripts/reproduce.py --zig`.

- `--build <путь>` задаёт каталог сборки. По умолчанию это `build-repro`.
- `--skip-report` пропускает вёрстку. Новые таблицы и графики находятся в `results/` в корне репозитория.
- `--report-only` собирает только PDF в `output/pdf/minimization.pdf`. Для исходной вёрстки нужны Times New Roman и Cambria Math.

Текст, таблицы и графики PDF относятся к [опубликованной серии](../report/results/). Новые расчёты сохраняются отдельно. Изменения в Word и исходниках Typst вносятся независимо.

**Влияние компилятора.** В повторной серии на Windows x64 число успешных запусков на 123 общих функциях совпало у MSVC 19.51 и Clang 19.1.7 из Zig 0.14.1. На изолированном отрезке T175 при ε = 10⁻¹⁰ и 10⁻¹² XuKong с MSVC достиг допуска с обоих стартов, с Clang поиск шага завершился отказом. На малых допусках округление может повлиять и на траекторию, и на итоговый признак успеха.

Команда `python framework/scripts/package.py` создаёт переносимый архив `output/minimization-project.zip` и проверяет контрольные суммы. Если в `build-repro` есть сборка для Windows, в архив также попадут `framework/bin/study.exe` и `framework/bin/unit.exe`.

## Устройство программы

| Компонент | Назначение |
|---|---|
| [core.hpp](include/opt/core.hpp), [core.cpp](src/core.cpp) | Интерфейсы `LineSearch` и `Minimizer`, внешний спуск, подсчёт операций и вызовов |
| [backtracking.hpp](include/opt/backtracking.hpp) | Общий цикл дробления шага для правил Армихо и немонотонного поиска |
| [experiment.hpp](include/opt/experiment.hpp), [experiment.cpp](src/experiment.cpp) | Отбор, контрольные запуски, журналирование и независимая оценка отрезка |
| [main.cpp](src/main.cpp) | Параметры командной строки |
| [problems.py](scripts/problems.py), [catalogue.json](research/catalogue.json) | Формулы, отрезки и аналитические решения 176 задач |
| [unit.cpp](tests/unit.cpp), [analysis.py](tests/analysis.py) | Численные проверки, тесты счётчиков и анализ короткой серии |

Для добавления правила реализуйте `LineSearch` в папке семейства и зарегистрируйте его с уникальным именем. Для изменения каталога отредактируйте [problems.py](scripts/problems.py), выполните `python framework/scripts/generate.py` и `python framework/scripts/appendix.py`, затем пересоберите программу. При изменении состава задач проверьте диапазоны идентификаторов в анализе, тестах и приложении А.

[К проекту](../) · [Как читать результаты](../report/results/)
