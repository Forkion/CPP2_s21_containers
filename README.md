## s21_containers
Реализация контейнеров из стандартной библиотеки шаблонов (STL). list (список), map (словарь), queue (очередь), set (множество), stack (стек), vector (вектор), array (массив), multiset (мультимножество).

## Сборка:
Тесты: make test

Покрытие: make gcov_report

Утечки: make valgrind_test

Покрытия через докер: make docker

## Мой вклад
Полная реализация контейнеров list и vector с тестами.

## Структура
```
src/
├── Dockerfile
├── Makefile
├── README.md
├── part1  # Мой вклад: s21_list.h, s21_list_iterators.h, s21_list.cpp, s21_vector.h, s21_vector.cpp, тесты
├── part2
├── part3  # Мой вклад: s21_list.cpp, s21_vector.cpp, тесты
├── s21_containers.h
└── s21_containersplus.h
```
