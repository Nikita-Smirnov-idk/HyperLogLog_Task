# HyperLogLog Pro Max++ (A3)

Репозиторий содержит:
- исходные коды реализованных алгоритмов (`include/`, `src/`, `main.cpp`);
- исходные данные, использованные при тестировании и анализе (`data/` — генерируются при запуске `./build/hyperloglog_experiment`);
- отчёт по оценке и анализу точности реализованных алгоритмов ([REPORT.md](REPORT.md)).

Сборка и запуск:
```bash
make
./build/untitled10
./build/hyperloglog_experiment
python3 scripts/plot_results.py
```
