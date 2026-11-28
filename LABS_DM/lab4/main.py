import os


class BoolFunction:
    def __init__(self, name, vector):
        self.name = name
        self.vector = vector
        self.n = 0

        while 2 ** self.n < len(vector):
            self.n += 1

        self.vars = [chr(97 + i) for i in range(self.n)]

    def get_binary(self, index):
        return bin(index)[2:].zfill(self.n)

    def is_t0(self):
        return self.vector[0] == '0'

    def is_t1(self):
        return self.vector[-1] == '1'

    def is_self_dual(self):
        for i in range(len(self.vector)):
            opposite = len(self.vector) - 1 - i

            if self.vector[i] == self.vector[opposite]:
                return False

        return True

    def is_monotone(self):
        for i in range(len(self.vector)):
            for j in range(len(self.vector)):

                if (i & j) != i:
                    continue

                if self.vector[i] == '1' and self.vector[j] == '0':
                    return False

        return True

    def get_zhegalkin(self):
        coefficients = [int(x) for x in self.vector]

        for bit in range(self.n):
            for mask in range(len(coefficients)):
                if mask & (1 << bit):
                    coefficients[mask] ^= coefficients[mask ^ (1 << bit)]

        return coefficients

    def polynomial_to_str(self):
        coefficients = self.get_zhegalkin()
        terms = []

        for mask in range(len(coefficients)):
            if coefficients[mask] == 1:

                if mask == 0:
                    terms.append('1')
                    continue

                term = ''

                for bit in range(self.n):
                    if mask & (1 << bit):
                        var_index = self.n - 1 - bit
                        term += self.vars[var_index]

                terms.append(term)

        if not terms:
            return '0'

        return ' ⊕ '.join(terms)

    # Проверка класса L
    def is_linear(self):
        coefficients = self.get_zhegalkin()

        for mask in range(len(coefficients)):
            # Наличие произведения двух и более переменных
            if mask.bit_count() >= 2 and coefficients[mask] == 1:
                return False

        return True

    def get_classes(self):
        return {
            'T0': self.is_t0(),
            'T1': self.is_t1(),
            'S': self.is_self_dual(),
            'M': self.is_monotone(),
            'L': self.is_linear()
        }

    # Вывод таблицы истинности
    def print_truth_table(self):
        print(f"\n--- Таблица истинности {self.name} ---")

        print(' | '.join(self.vars) + ' | F')
        print('-' * (4 * self.n + 5))

        for i in range(len(self.vector)):
            binary = self.get_binary(i)
            print(' | '.join(binary) + f' | {self.vector[i]}')


class App:
    def __init__(self):
        self.functions = []

        self.classes = ['T0', 'T1', 'S', 'M', 'L']

    # Ввод системы функций
    def input_system(self):
        self.functions = []

        print("\n--- Ввод системы функций ---")

        while True:
            try:
                count = int(input("Количество функций (1-4): "))

                if 1 <= count <= 4:
                    break

                print("Ошибка: количество функций должно быть от 1 до 4!")

            except ValueError:
                print("Ошибка: введите целое число!")

        for i in range(count):
            print(f"\nФункция №{i + 1}")

            name = input("Имя функции: ").strip()

            if not name:
                name = f"f{i + 1}"

            while True:
                vector = input("Вектор функции: ").replace(" ", "")

                if not all(c in '01' for c in vector):
                    print("Ошибка: вектор должен состоять только из 0 и 1!")
                    continue

                if len(vector) not in [2, 4, 8]:
                    print("Ошибка: длина вектора должна быть 2, 4 или 8!")
                    continue

                break

            func = BoolFunction(name, vector)
            self.functions.append(func)

            print(f"Функция {name} успешно добавлена.")

    # Вывод информации о функции
    def print_function_info(self, func):
        print(f"\nФункция {func.name}")
        print(f"Вектор: {func.vector}")
        print(f"Количество переменных: {func.n}")

        print("Полином Жегалкина:")
        print(func.polynomial_to_str())

        print("\nПринадлежность классам:")

        results = func.get_classes()

        for class_name, belongs in results.items():
            status = '+' if belongs else '-'
            print(f"{class_name}: {status}")

    # Построение матрицы принадлежности классам
    def print_matrix(self):
        print("\n--- Матрица принадлежности замкнутым классам ---")

        header = f"{'Функция':<12}"

        for class_name in self.classes:
            header += f"{class_name:^8}"

        print(header)
        print("-" * len(header))

        for func in self.functions:
            results = func.get_classes()

            row = f"{func.name:<12}"

            for class_name in self.classes:
                symbol = '+' if results[class_name] else '-'
                row += f"{symbol:^8}"

            print(row)

    # Проверка функциональной полноты
    def is_complete(self, functions):
        if not functions:
            return False

        for class_name in self.classes:

            # Если все функции принадлежат одному классу,
            # система не является полной
            if all(func.get_classes()[class_name] for func in functions):
                return False

        return True

    # Проверка, является ли система базисом
    def is_basis(self):
        if not self.is_complete(self.functions):
            return False

        # По очереди удаляем каждую функцию
        for i in range(len(self.functions)):
            reduced_system = self.functions[:i] + self.functions[i + 1:]

            # Если после удаления система осталась полной,
            # значит, исходная система не является базисом
            if self.is_complete(reduced_system):
                return False

        return True

    # Анализ системы
    def analyze_system(self):
        if not self.functions:
            print("Сначала введите систему функций!")
            input("\nНажмите Enter...")
            return

        print("\n========================================")
        print("       АНАЛИЗ СИСТЕМЫ ФУНКЦИЙ")
        print("========================================")

        for func in self.functions:
            self.print_function_info(func)

        self.print_matrix()

        print("\n--- Проверка функциональной полноты ---")

        complete = self.is_complete(self.functions)

        if complete:
            print("Система является ФУНКЦИОНАЛЬНО ПОЛНОЙ.")

            print("\nПроверка базиса:")

            if self.is_basis():
                print("Система является БАЗИСОМ.")
                print("Удаление любой функции нарушает полноту.")
            else:
                print("Система НЕ является базисом.")

                for i in range(len(self.functions)):
                    reduced = self.functions[:i] + self.functions[i + 1:]

                    if self.is_complete(reduced):
                        print(
                            f"Можно удалить функцию "
                            f"{self.functions[i].name}."
                        )

        else:
            print("Система НЕ является функционально полной.")
            print("Следовательно, система НЕ является базисом.")

            print("\nПричины неполноты:")

            for class_name in self.classes:
                if all(
                    func.get_classes()[class_name]
                    for func in self.functions
                ):
                    print(
                        f"Все функции принадлежат классу {class_name}."
                    )

        input("\nНажмите Enter...")

    # Очистка консоли
    def clear(self):
        os.system("cls" if os.name == "nt" else "clear")

    # Главное меню
    def manager(self):
        while True:
            self.clear()

            print("""
=== ЛАБОРАТОРНАЯ РАБОТА 4: ФУНКЦИОНАЛЬНАЯ ПОЛНОТА ===

1 - Ввести систему функций
2 - Определить функциональную полноту и базис
0 - Выход
""")

            choice = input("Действие: ")

            match choice:
                case "0":
                    break

                case "1":
                    self.input_system()
                    input("\nНажмите Enter...")

                case "2":
                    self.analyze_system()

                case _:
                    print("Неверный ввод!")
                    input("Нажмите Enter...")


app = App()
app.manager()
