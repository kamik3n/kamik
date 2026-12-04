# Лабораторные работы по C++

Три проекта на C++17: проверка окружения, модульное тестирование и сравнение алгоритмов сортировки. Все проекты собираются из корня через CMake.

| Работа | Вариант | Что делает программа |
| --- | --- | --- |
| [1. EnvironmentTest](EnvironmentTest) | № 1 — «Информация о сборке» | Выводит компилятор и его версию, стандарт C++, тип сборки и разрядность. |
| [2. BasicUT](BasicUT) | Общая часть | Переводит единицы длины. Отдельный раннер проверяет четыре преобразования, ноль и два вида ошибок. |
| [3. Benchmark](Benchmark) | Общая часть | Сравнивает классическую пузырьковую сортировку и `std::sort` на целых числах, вещественных числах и строках. |

## Требования

- CMake 3.10 или новее. Для команд с генератором Visual Studio 2022 ниже нужен CMake 3.21 или новее.
- Компилятор с поддержкой C++17. На Windows подходит Visual Studio 2022 с компонентом «Разработка классических приложений на C++».

## Сборка на Windows

Команды выполняются в PowerShell из каталога, где лежит корневой `CMakeLists.txt`.

```powershell
cmake -S . -B build-vs -G "Visual Studio 17 2022"
cmake --build build-vs --config Debug
cmake --build build-vs --config Release
```

## Запуск лабораторных

### 1. EnvironmentTest

```powershell
.\build-vs\EnvironmentTest\Debug\EnvironmentTest.exe
.\build-vs\EnvironmentTest\Release\EnvironmentTest.exe
```

Начальная строка вывода — `EnvironmentTest OK`. Далее программа выводит параметры сборки. Надпись Debug или Release выбирается по наличию макроса `NDEBUG`.

### 2. BasicUT

```powershell
.\build-vs\BasicUT\Debug\BasicUT.exe --in 1500 --ct 0
.\build-vs\BasicUT\Debug\BasicUTRunner.exe
```

Первый вызов выводит `1500 MillimeterToMeter equals 1.5`. Параметр `--in` задаёт исходное число, а `--ct` выбирает преобразование.

| Код | Из | В |
| --- | --- | --- |
| 0 | Миллиметры | Метры |
| 1 | Сантиметры | Метры |
| 2 | Дециметры | Метры |
| 3 | Метры | Километры |

### 3. Benchmark

```powershell
.\build-vs\Benchmark\Release\BenchmarkUTRunner.exe
```

Для каждого типа раннер проверяет векторы размеров 0, 1, 2, 1000 и 5000. Алгоритмы получают копии одинаковых исходных данных. Раннер печатает время в микросекундах и проверяет порядок элементов через `std::is_sorted`.

## Запуск всех тестов

```powershell
ctest --test-dir build-vs -C Debug --output-on-failure
```

В CTest зарегистрированы `BasicUTRunner` и `BenchmarkUTRunner`. Для подробного вывода замеров можно запустить `ctest --test-dir build-vs -C Release -R BenchmarkUTRunner -V`.

