# Canto temp

> Лёгкий шаблонизатор на C++, вдохновлённый синтаксисом Twig / Jinja.

[![C++](https://img.shields.io/badge/C++-17%2B-blue.svg)]()
[![Status](https://img.shields.io/badge/status-active%20development-orange.svg)]()

## О проекте

**Canto temp** — это шаблонизатор, написанный на C++, цель которого — предоставить лёгкий движок с синтаксисом, близким к популярному PHP-шаблонизатору **Twig** (который сам основан на Jinja и Django).

Проект зародился как учебный: автор познакомился с шаблонизаторами на C++ на GitHub, обнаружил, что существующим решениям не хватает некоторых функций, и попытался их доработать, но вскоре понял, что доработка существующего кода может быть столь же сложной, как и разработка нового, а синтаксис также не вполне современен. Так возникла мотивация создать собственный проект и глубже изучить C++.

Автор не стремится к совершенству: сначала реализуется базовый функционал, необходимый для простейших сайтов, а возможности расширяются по мере необходимости. В будущем проект, возможно, будут использовать и другие программисты.

## Возможности

### Реализовано

- **Загрузка шаблонов**: чтение шаблонов из строк и из файлов, обработка ошибок для несуществующих файлов.
- **Проверка синтаксиса**: проверка синтаксиса шаблонов для корректного отображения ошибок.
- **Токенизация**: собственные токены с набором символов для чтения синтаксиса.
- **Доступ к переменным**: доступ к переменным, элементам массива и элементам `vector`.
- **Условные блоки**: инструкции `if` / `else` / `endif`.
- **Циклы**: тег `for`.
- **Наследование шаблонов**: `extends`, `block`, `parent()` — дочерний шаблон может включать содержимое родительского и добавлять собственные элементы.
- **Включение шаблонов**: тег `include` для вставки одного шаблона в другой.
- **Фильтры**: поддержка фильтров, включая некоторые стандартные; возможность добавления пользовательских фильтров.
- **Инструкции клиента**: возможность добавления пользовательских инструкций.
- **Комментарии**: вставка комментариев в шаблоны.
- **Экранирование HTML**: экранирование вывода.
- **`strip_html`**: удаление HTML-тегов.
- **Тернарный оператор**.
- **Оператор нулевой коалесценции** (`??`).
- **Создание кастомных переменных**.
- **Оптимизация вывода**:
  - схлопывание множественных пробелов (`collapse_space`);
  - удаление переходов на новую строку (`remove_line_feed`);
  - схлопывание последовательностей переносов (`collapse_line_feed`);
  - список тегов-исключений, внутри которых пробелы не трогаются (например, `<nospace>`);
  - исправлено появление лишних символов в вёрстке.
- **Оптимизация выполнения кода по скорости**.
- **Внутренние утилиты**: `getBoolDicVar`, `isEmptyDicVar` и `compare` перенесены в `tools`.

### В планах

- **Оптимизация `ifInstruction`**: при `taken == false` можно пропускать весь блок.

### Позиционирование и ограничения

- Синтаксис и функциональность в основном заимствованы у **Twig** (PHP).
- Автор признаёт, что по производительности и функциональности проект может уступать существующим решениям на C++ (например, **inja**).
- Проект находится в активной разработке и не предназначен для производственного использования.

## Требования

- Компилятор C++ (стандарт **TODO**, рекомендуется C++17 или выше)
- Система сборки: **TODO** (CMake / Makefile и т.д.)
- **nlohmann/json** — используется для передачи данных в шаблон (см. пример ниже)

## Сборка

**TODO**: добавьте конкретные шаги сборки в соответствии со структурой проекта, например:

```bash
git clone <repository-url>
cd canto-temp
mkdir build && cd build
cmake ..
make
```

## Быстрый старт

Шаблон можно загрузить **из файла** (`setFileName`) или **из строки** (`setContent`). Ниже показаны оба варианта.

### Вариант 1: шаблон из файла

```cpp
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "canto_temp/parser.hpp"          // TODO: точный путь к заголовку
#include "canto_temp/content_settings.hpp"
#include "canto_temp/params_settings.hpp"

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
    std::vector<std::string> exceptions{"nospace"};
    std::shared_ptr<canto_temp::ParamsSettings> ps =
        std::make_shared<canto_temp::ParamsSettings>(exceptions);
    ps->setFlag(
        (int)canto_temp::Params::collapse_space
        | (int)canto_temp::Params::remove_line_feed
    );

    // 3. Настройки шаблона — из файла
    std::string file_name{"public/view/html/index/index.html"};
    std::string output{};

    canto_temp::ContentSettings contentSettings;
    contentSettings.setFileName(file_name);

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

### Вариант 2: шаблон из строки

```cpp
std::string content = "Canto temp content";
canto_temp::ContentSettings contentSettings;
contentSettings.setContent(content);

std::string output{};
canto_temp::Parser parser;
parser.initParser(output, contentSettings, ps);
parser.assign(list_vars);
parser.render();

std::cout << output << std::endl;
parser.shutdown();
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
std::vector<std::string> exceptions{"nospace"};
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
- **Теги из списка исключений** — их содержимое не нормализуется: пробелы и переносы внутри сохраняются как есть. Это позволяет сохранять значимые пробелы там, где они нужны (например, внутри `<nospace>`, `<pre>` и т.п.).

> **Примечание**: `collapse_line_feed` и `remove_line_feed` логически взаимоисключающи. Рекомендуется не задавать их одновременно; при необходимости приоритет стоит задокументировать (например, `remove_line_feed` побеждает).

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
<nospace>
    <div       class="4"      >{% if content.comments %}
    <div>"    STOP                  {{ title }}"          </div>
    {% if content.comments %}
        {% if content.g %}
            <div>"STOP {{ title }}"</div>
        {% endif %}
    {% endif %}
{% endif %}</div>
</nospace>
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

### Управление пробелами

См. раздел [«Управление пробелами»](#управление-пробелами).

## Структура проекта

**TODO**: опишите структуру каталогов и ключевые файлы.

## Участие в разработке

Проект является личным учебным проектом, но автор выразил надежду, что в будущем им смогут пользоваться и другие программисты. Предложения и отзывы приветствуются.

## Лицензия

**TODO**: укажите лицензию проекта (например, MIT, Apache 2.0 и т.д.).

## Ссылки

- Страница проекта: [Tolsedum — Canto temp](https://tolsedum.ru/canto-temp/)
