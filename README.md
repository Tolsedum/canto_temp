# Canto temp

> Лёгкий шаблонизатор на C++, вдохновлённый синтаксисом Twig / Jinja.

[![C++](https://img.shields.io/badge/C++-17%2B-blue.svg)]()
[![Status](https://img.shields.io/badge/status-active%20development-orange.svg)]()

## О проекте

**Canto temp** — это шаблонизатор, написанный на C++, цель которого — предоставить лёгкий движок с синтаксисом, близким к популярному PHP-шаблонизатору **Twig** (который сам основан на Jinja и Django).

Проект зародился как учебный: автор познакомился на GitHub с шаблонизатором **ginger**, написанным на C++. После попытки внедрить его в новый проект выяснилось, что существующим решениям не хватает некоторых функций, а доработка чужого кода сопоставима по сложности с разработкой нового. К тому же синтаксис оказался не вполне современным. Так возникла мотивация создать собственный проект и глубже изучить C++.

Автор не стремится к совершенству: сначала реализуется базовый функционал, необходимый для простейших сайтов, а возможности расширяются по мере необходимости. В будущем проект, возможно, будут использовать и другие программисты.

## Возможности

### Реализовано

- **Загрузка шаблонов**: чтение шаблонов из строк и из файлов, обработка ошибок для несуществующих файлов.
- **Проверка синтаксиса**: проверка синтаксиса шаблонов для корректного отображения ошибок.
- **Условные блоки**: инструкции `if` / `elseif` / `else` / `endif`.
- **Циклы**: тег `for`.
- **Наследование шаблонов**: `extends`, `block`, `parent()` — дочерний шаблон может включать содержимое родительского и добавлять собственные элементы.
- **Включение шаблонов**: тег `include` для вставки одного шаблона в другой.
- **Фильтры**: поддержка фильтров, включая стандартные; возможность добавления пользовательских фильтров (полный список — в разделе [«Фильтры»](#фильтры)).
- **Инструкции клиента**: возможность добавления пользовательских инструкций.
- **Комментарии**: вставка комментариев в шаблоны.
- **Тернарный оператор**.
- **Оператор нулевой коалесценции** (`??`).
- **Создание кастомных переменных**.
- **Оптимизация вывода**:
  - схлопывание множественных пробелов (`collapse_space`);
  - удаление переходов на новую строку (`remove_line_feed`);
  - схлопывание последовательностей переносов (`collapse_line_feed`);
  - список тегов-исключений, внутри которых пробелы не трогаются (например, `<freespace>`);
- **Оптимизация выполнения кода по скорости**.

### Фильтры

Реализованы следующие фильтры:

**Строковые**

- `capitalize` — первая буква заглавная
- `format` — форматирование строки
- `lower` — в нижний регистр
- `nl2br` — переносы строк → `<br>`
- `replace` — замена подстрок
- `strip_html` — удаление HTML-тегов
- `trim` — удаление пробелов по краям
- `upper` — в верхний регистр
- `escape` / `e` — экранирование HTML

**Числовые**

- `abs` — модуль числа
- `round` — округление

**Массивы и коллекции**

- `batch` — разбиение массива на группы
- `column` — извлечение колонки из массива объектов
- `first` — первый элемент
- `join` — склейка массива
- `keys` — ключи массива/объекта
- `last` — последний элемент
- `length` — длина (строка, массив, объект)
- `merge` — слияние массивов/объектов
- `reverse` — обратный порядок

**Прочее**

- `default` — значение по умолчанию
- `json_encode` — сериализация в JSON

### В планах

- **Отладочный вывод**: вывод предупреждений (warnings) для отладки шаблонов.
- **Обработка ошибок**: создать объект-исключение (`throw`) для ошибок парсинга и рендеринга.
- **Расширение синтаксиса по мере необходимости**: ориентир — [документация Twig](https://ruden.github.io/twig-docs-ru/templates.html). Кандидаты на добавление:
  - `for` с `else` (если коллекция пуста);
  - `set` для присваивания переменных;
  - `apply`/`filter` для применения фильтра к блоку;
  - `autoescape` и стратегии экранирования (`js`, `css`, `url`, `html_attr`);
  - `verbatim` для вывода сырых `{{ }}`;
  - макросы (`macro`);
  - `use` для множественного наследования шаблонов;
  - именованные аргументы функций и фильтров;
  - `matches`, `starts with`, `ends with`, `is` (тесты);
  - операторы `..` (range), `~` (конкатенация), `**` (степень);
  - управление пробелами на уровне тегов (`{%-`, `-%}`, `{{-`, `-}}`).

### Позиционирование и ограничения

- Синтаксис и функциональность в основном заимствованы у **Twig** (PHP).
- Автор признаёт, что по производительности и функциональности проект может уступать существующим решениям на C++ (например, **inja**).
- Проект находится в активной разработке: функциональность и API могут меняться.

## Требования

- Компилятор C++ (рекомендуется C++17 или выше)
- Система сборки: `make`
- **nlohmann/json** — используется для передачи данных в шаблон (см. пример ниже)

## Сборка

```bash
make
```

## Быстрый старт

Шаблон можно загрузить **из файла** (`setFileName`) или **из строки** (`setContent`). Ниже показан вариант с файлом; вариант со строкой — в закомментированном фрагменте.

### Пример

```cpp
#include <iostream>
#include "canto_temp/Parser.hpp"

int main() {
    // 1. Данные для шаблона
    std::vector<std::map<std::string, nlohmann::json>> xs;
    xs.push_back({
        { "enable", true },
        { "url",    "http://example.com" },
        { "value",  "Example" },
    });
    xs.push_back({
        { "enable", false },
        { "url",    "undefined" },
        { "value",  std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9} },
    });
    xs.push_back({
        { "enable", true },
        { "url",    "http://google.com" },
        { "value",  "Google" },
    });

    std::map<std::string, nlohmann::json> list_vars;
    list_vars["title"] = "Sample Site";
    list_vars["xs"]    = xs;

    std::map<std::string, nlohmann::json> par;
    par["comments"]  = "string";
    par["comments1"] = "d";
    list_vars["content"] = par;
    list_vars["count"]   = 1;

    list_vars["items"] = {
        "user1", "user2", "user3", "user4", "user5", "user6", "user7"
    };

    // 2. Настройки обработки вывода
    std::vector<std::string> exceptions{"freespace"};
    std::shared_ptr<canto_temp::ParamsSettings> ps =
        std::make_shared<canto_temp::ParamsSettings>(exceptions);
    ps->setFlag(
        (int)canto_temp::Params::collapse_space
        | (int)canto_temp::Params::remove_line_feed
    );

    canto_temp::ContentSettings contentSettings;
    std::string output{};

    // 3. Настройки шаблона — из файла
    std::string file_name{"public/view/html/index/index.html"};
    contentSettings.setFileName(file_name);

    // шаблон из строки
    // std::string content = "Canto temp content";
    // contentSettings.setContent(content);

    // 4. Рендер
    canto_temp::Parser parser;
    parser.initParser(output, contentSettings, ps);
    parser.assign(list_vars);
    parser.render();

    output.append(1, '\n');
    std::cout << output << std::endl;

    parser.shutdown();
    output.clear();

    return 0;
}
```

### Что здесь происходит

- **`list_vars`** — словарь переменных, доступных в шаблоне. Значения — `nlohmann::json`, поэтому можно передавать строки, числа, массивы, вложенные объекты (`content.comments`, `content.comments1`), `vector` и т.д.
- **`ContentSettings::setFileName`** — указывает файл шаблона.
- **`ContentSettings::setContent`** — задаёт шаблон строкой (удобно для небольших шаблонов и тестов).
- **`ParamsSettings`** — управляет нормализацией пробелов и переносов строк; в конструктор передаётся список тегов-исключений (см. [«Управление пробелами»](#управление-пробелами)).
- **`Parser::initParser(output, contentSettings, ps)`** — инициализация: куда писать результат, какой шаблон обрабатывать, с какими параметрами.
- **`Parser::assign(list_vars)`** — передача переменных.
- **`Parser::render()`** — выполнение рендера; результат дописывается в `output`.
- **`Parser::shutdown()`** — освобождение ресурсов.

> **Примечание**: `setFileName` и `setContent` — взаимоисключающие способы задания шаблона. Используйте один из них.

## Управление пробелами

Шаблонизатор умеет нормализовать пробелы и переносы строк в итоговом выводе. Поведение управляется битовыми флагами `canto_temp::Params`:

```cpp
enum class Params {
    /// Схлопывать множественные пробелы в один.
    collapse_space = 1 << 0,
    /// Схлопывать последовательности переносов строк (LF/CR) в один символ переноса.
    collapse_line_feed = 1 << 1,
    /// Полностью удалять символы переноса строки.
    remove_line_feed = 1 << 2
};
```

Флаги передаются через `ParamsSettings` вместе со списком тегов-исключений:

```cpp
std::vector<std::string> exceptions{"freespace"};
std::shared_ptr<canto_temp::ParamsSettings> ps =
    std::make_shared<canto_temp::ParamsSettings>(exceptions);
ps->setFlag(
    (int)canto_temp::Params::collapse_space
    | (int)canto_temp::Params::remove_line_feed
);
```

Поведение:

- `collapse_space` — множественные пробелы вне тегов-исключений схлопываются в один.
- `collapse_line_feed` — последовательности переносов строк схлопываются в один.
- `remove_line_feed` — переносы строк удаляются полностью.
- **Теги из списка исключений** — их содержимое не нормализуется: пробелы и переносы внутри сохраняются как есть. Это позволяет сохранять значимые пробелы там, где они нужны (например, внутри `<freespace>`, `<pre>` и т.п.).

> **Примечание**: `collapse_line_feed` и `remove_line_feed` логически взаимоисключающи. `remove_line_feed` побеждает.

Нормализация применяется к **итоговому выводу** после раскрытия `extends`, `block`, `parent()` и `include` — поэтому вставленный контент и содержимое дочерних блоков обрабатываются единообразно.

## Синтаксис

Синтаксис ориентирован на **Twig**. Ниже приведены примеры; фактическая поддержка зависит от текущей реализации.

### Переменные и доступ к данным

```twig
{{ variable }}
{{ user.name }}
{{ items[0] }}
```

### Условия и тернарный оператор

```twig
{% if condition %}
    ...
{% elseif condition2 %}
    ...
{% else %}
    ...
{% endif %}

{{ a ? b : c }}
```

### Оператор нулевой коалесценции

```twig
{{ value ?? "default" }}
```

### Циклы

```twig
{% for item in items %}
    {{ item }}
{% endfor %}
```

Пример с данными из «Быстрого старта»:

```twig
<ul>
{% for x in xs %}
    {% if x.enable %}
        <li><a href="{{ x.url }}">{{ x.value }}</a></li>
    {% endif %}
{% endfor %}
</ul>
```

### Наследование шаблонов

`main.html` (родитель):

```twig
<!DOCTYPE html>
<html>
    <head>
        {% block head %}
            <link rel="stylesheet" href="view/styles/vital.min.css"/>
            <title>{% block title %}{% endblock %} - My Webpage</title>
        {% endblock %}
    </head>
    <body>
        <div id="content">{% block content %}{% endblock %}</div>
        <div id="footer">
            {% block footer %}
                &copy; Copyright 2011 by <a href="https://example.com/">you</a>.
            {% endblock %}
        </div>
    </body>
</html>
```

`index.html` (наследник):

```twig
{% extends "public/view/html/main.html" %}

{% block title %}Title{% endblock %}

{% block head %}
    {{ parent() }}
    <style type="text/css">
        .important { color: #336699; }
    </style>
{% endblock %}

{% block content %} This content
{% include "tests/if_else/source1.html" %}
<freespace>
    <div       class="4"      >{% if content.comments %}
    <div>"    STOP                  {{ title }}"          </div>
    {% if content.comments %}
        {% if content.g %}
            <div>"STOP {{ title }}"</div>
        {% endif %}
    {% endif %}
{% endif %}</div>
</freespace>
{% endblock %}

{% block footer %}
{{ parent() }}
this         footer
{% endblock %}
```

`source1.html` (включаемый):

```twig
<div class="1">{% if content.comments1 is not empty %}
    "Div number 1                              "
{% endif %}</div>
```

### Включение шаблонов

```twig
{% include "header.twig" %}
```

### Фильтры и экранирование

```twig
{{ html_content | strip_html }}
{{ user_input | escape }}
```

### Комментарии

```twig
{# это комментарий #}
```

## Участие в разработке

Проект является личным учебным проектом, но автор выразил надежду, что в будущем им смогут пользоваться и другие программисты. Предложения и отзывы приветствуются.

## Лицензия

[MIT](LICENSE)

## Ссылки

- Страница проекта: [Tolsedum — Canto temp](https://tolsedum.ru/canto_temp/)
```