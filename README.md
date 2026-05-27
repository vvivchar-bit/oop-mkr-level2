# Модульна контрольна робота з ООП — Рівень 2

## НД “Об'єктно орієнтоване програмування”

У репозиторії розміщено матеріали до **МКР Рівень 2** з дисципліни **“Об'єктно орієнтоване програмування”**.

Для завдань підготовлено:

- C++ приклади;
- Markdown-таблиці;
- скріншоти результатів виконання;
- короткі пояснення до кожного завдання.

---

## Структура файлів

| № | Тема | Основний файл | Результат |
|---|---|---|---|
| 1 | Interface Segregation Principle | [01_interface_segregation.cpp](01_interface_segregation.cpp) | [01_result_interface_segregation.png](01_result_interface_segregation.png) |
| 2 | Observer: параметри Update, Push/Pull модель | [02_observer_update.cpp](02_observer_update.cpp) | [02_result_observer_update.png](02_result_observer_update.png) |
| 3 | Стабільність ООП-коду та Visitor | [03_oop_vs_visitor_stability.cpp](03_oop_vs_visitor_stability.cpp) | [03_result_oop_vs_visitor_stability.png](03_result_oop_vs_visitor_stability.png) |
| 4 | Рекурсивність Decorator | [04_decorator_recursion.cpp](04_decorator_recursion.cpp) | [04_result_decorator_recursion.png](04_result_decorator_recursion.png) |
| 5 | Закон Деметри | [05_law_of_demeter.cpp](05_law_of_demeter.cpp) | [05_result_law_of_demeter.png](05_result_law_of_demeter.png) |
| 6 | Порівняльна характеристика патернів | [06_pattern_comparison.md](06_pattern_comparison.md) | [06_result_pattern_comparison.png](06_result_pattern_comparison.png) |
| 7 | Заміна switch поліморфізмом | [07_switch_to_polymorphism.cpp](07_switch_to_polymorphism.cpp) | [07_result_switch_to_polymorphism.png](07_result_switch_to_polymorphism.png) |
| 8 | Порівняння процедурного та ООП підходів | [08_procedural_vs_oop.md](08_procedural_vs_oop.md) | Markdown-таблиця |

---

## Середовище виконання

Для компіляції C++ прикладів використовувався:

- Developer PowerShell for Visual Studio;
- Microsoft C++ Compiler;
- мова програмування C++.

Компіляція виконувалась командою:

```powershell
cl /EHsc /utf-8 filename.cpp
```

Перед запуском для коректного відображення української мови в терміналі використовувалась команда:

```powershell
chcp 65001
```

Запуск програми:

```powershell
.\filename.exe
```

---

## Опис виконаних завдань

### Завдання 1. Розділення великих інтерфейсів

**Файл:** [01_interface_segregation.cpp](01_interface_segregation.cpp)  
**Результат:** [01_result_interface_segregation.png](01_result_interface_segregation.png)

У завданні розглянуто принцип **Interface Segregation Principle**. Основна ідея полягає в тому, що клас не повинен реалізовувати методи, які йому не потрібні. У прикладі показано “товстий” інтерфейс, який змушує клас реалізовувати зайву поведінку. Потім цей інтерфейс розділено на менші інтерфейси.

---

### Завдання 2. Параметри методу Update у патерні Observer

**Файл:** [02_observer_update.cpp](02_observer_update.cpp)  
**Результат:** [02_result_observer_update.png](02_result_observer_update.png)

У завданні розглянуто патерн **Observer / Спостерігач** і два підходи до передавання даних через метод `Update`.

Показано:

- **Push-модель** — суб’єкт сам передає готові дані спостерігачам;
- **Pull-модель** — суб’єкт передає посилання на себе, а спостерігач сам отримує потрібні дані через геттери.

---

### Завдання 3. Стабільність ООП-коду при додаванні нових операцій і типів

**Файл:** [03_oop_vs_visitor_stability.cpp](03_oop_vs_visitor_stability.cpp)  
**Результат:** [03_result_oop_vs_visitor_stability.png](03_result_oop_vs_visitor_stability.png)

У завданні показано різницю між звичайним ООП і патерном **Visitor**.

У звичайному ООП легко додавати нові типи, але складніше додавати нові операції. У Visitor навпаки: нові операції додавати зручно, але додавання нового типу потребує змін у visitor-інтерфейсі та всіх конкретних visitor-класах.

---

### Завдання 4. Рекурсивність декорування у патерні Decorator

**Файл:** [04_decorator_recursion.cpp](04_decorator_recursion.cpp)  
**Результат:** [04_result_decorator_recursion.png](04_result_decorator_recursion.png)

У завданні показано, що декоратор може огортати інший декоратор. Виклик методу верхнього декоратора проходить через увесь ланцюжок вкладених об’єктів і поступово формує фінальний результат.

---

### Завдання 5. Закон Деметри

**Файл:** [05_law_of_demeter.cpp](05_law_of_demeter.cpp)  
**Результат:** [05_result_law_of_demeter.png](05_result_law_of_demeter.png)

У завданні показано правило “не більше однієї крапки”. Поганий варіант використовує ланцюжок викликів:

```cpp
booking.getClient().getAddress().getCity();
```

Правильний варіант використовує делегування:

```cpp
booking.getClientCity();
```

---

### Завдання 6. Порівняльна характеристика патернів проєктування

**Файл:** [06_pattern_comparison.md](06_pattern_comparison.md)  
**Результат:** [06_result_pattern_comparison.png](06_result_pattern_comparison.png)

У завданні підготовлено таблицю порівняння породжувальних, структурних і поведінкових патернів проєктування. Для кожного патерну наведено категорію, призначення, проблему, яку він вирішує, і короткий приклад використання.

---

### Завдання 7. Заміна switch поліморфізмом

**Файл:** [07_switch_to_polymorphism.cpp](07_switch_to_polymorphism.cpp)  
**Результат:** [07_result_switch_to_polymorphism.png](07_result_switch_to_polymorphism.png)

У завданні показано рефакторинг коду: заміну повторюваного `switch` за типом об’єкта на поліморфізм. У правильному варіанті кожен клас сам реалізує свою поведінку через віртуальні методи.

---

### Завдання 8. Порівняння функціонально-процедурного та об’єктно-орієнтованого підходів

**Файл:** [08_procedural_vs_oop.md](08_procedural_vs_oop.md)

У завданні підготовлено таблицю порівняння функціонально-процедурного та об’єктно-орієнтованого підходів за критеріями: функції, типи даних, команди, тип моделі програмування та рекомендації щодо використання.

---

## Висновок

У межах МКР Рівень 2 було розглянуто важливі принципи та патерни об’єктно-орієнтованого програмування.

Було виконано практичні приклади для принципу розділення інтерфейсів, патернів Observer, Decorator і Visitor, Закону Деметри, а також рефакторингу `switch` через поліморфізм.

Окремо підготовлено таблиці для порівняння патернів проєктування та порівняння функціонально-процедурного й об’єктно-орієнтованого підходів.
