#!/usr/bin/env python3
"""Подсчёт метрик объектной модели лабораторной работы №3 «Система доставки еды».

Разбирает заголовки lab3/include: классы предметной области, поля,
содержательные методы, ассоциации и классы исключений. Возвращает
ненулевой код выхода, если какой-то минимум из ТЗ не достигнут.

Запуск из корня репозитория:

    python3 lab3/tools/metrics.py
"""

import pathlib
import re
import sys

MINIMUMS = {
    "classes": 50,
    "exceptions": 12,
    "fields": 150,
    "methods": 100,
    "associations": 30,
}

INCLUDE_ROOT = pathlib.Path(__file__).resolve().parent.parent / "include"

CLASS_PATTERN = re.compile(r"^class\s+(\w+)(?:\s*:\s*public\s+([\w:]+))?\s*$", re.MULTILINE)
FIELD_PATTERN = re.compile(r"(\w+)\s*;\s*$")
NAME_PATTERN = re.compile(r"(operator\s*[^\s(]+|~?\w+)\s*$")


def strip_comments(text):
    """Удаляет блочные и строчные комментарии."""
    without_block = re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL)
    return re.sub(r"//[^\n]*", "", without_block)


def extract_classes(text):
    """Пары «имя, база, тело» для каждого объявления class в файле."""
    result = []
    for match in CLASS_PATTERN.finditer(text):
        opening = text.find("{", match.end())
        if opening == -1:
            continue
        depth = 0
        for position in range(opening, len(text)):
            if text[position] == "{":
                depth += 1
            elif text[position] == "}":
                depth -= 1
                if depth == 0:
                    result.append((match.group(1), match.group(2) or "",
                                   text[opening:position]))
                    break
    return result


def member_lines(body):
    """Строки-объявления членов: отступ в четыре пробела, конец на «;»."""
    for line in body.splitlines():
        if line.startswith("    ") and not line.startswith("     ") and line.rstrip().endswith(";"):
            yield line


def fields_of(body):
    """Поля: объявления без скобок с завершающим подчёркиванием."""
    names = []
    for line in member_lines(body):
        if "(" in line:
            continue
        match = FIELD_PATTERN.search(line)
        if match and match.group(1).endswith("_"):
            names.append(match.group(1))
    return names


def methods_of(body, class_name, fields):
    """Содержательные методы: без конструкторов, деструкторов, геттеров и сеттеров."""
    accessors = {name.rstrip("_") for name in fields}
    names = []
    for line in member_lines(body):
        if "(" not in line:
            continue
        match = NAME_PATTERN.search(line[:line.index("(")])
        if not match:
            continue
        name = match.group(1).replace(" ", "")
        if name in (class_name, "~" + class_name):
            continue
        if name in accessors or name.startswith("set"):
            continue
        names.append(name)
    return names


def associations_of(body, class_name, all_classes):
    """Классы модели, упомянутые в теле как типы полей или параметров."""
    linked = set()
    for other in all_classes:
        if other != class_name and re.search(r"\b" + re.escape(other) + r"\b", body):
            linked.add(other)
    return sorted(linked)


def parse_model():
    """Список записей по каждому классу каждого заголовка."""
    model = []
    for header in sorted(INCLUDE_ROOT.rglob("*.h")):
        text = strip_comments(header.read_text(encoding="utf-8"))
        for name, base, body in extract_classes(text):
            fields = fields_of(body)
            model.append({
                "name": name,
                "base": base,
                "body": body,
                "fields": fields,
                "methods": methods_of(body, name, fields),
                "package": header.parent.name,
                "is_exception": header.parent.name == "error",
            })
    return model


def main():
    model = parse_model()
    if not model:
        print("Заголовки не найдены:", INCLUDE_ROOT)
        return 1

    all_names = {entry["name"] for entry in model}
    totals = {"classes": 0, "exceptions": 0, "fields": 0, "methods": 0, "associations": 0}
    for entry in model:
        entry["associations"] = associations_of(entry["body"], entry["name"], all_names)
        totals["fields"] += len(entry["fields"])
        totals["methods"] += len(entry["methods"])
        totals["associations"] += len(entry["associations"])
        if entry["is_exception"]:
            totals["exceptions"] += 1
        else:
            totals["classes"] += 1

    titles = {
        "classes": "Классы (без исключений)",
        "exceptions": "Классы исключений",
        "fields": "Поля",
        "methods": "Содержательные методы",
        "associations": "Ассоциации",
    }
    failed = False
    for key in ("classes", "exceptions", "fields", "methods", "associations"):
        actual = totals[key]
        required = MINIMUMS[key]
        verdict = "OK" if actual >= required else "НЕ ВЫПОЛНЕНО"
        if actual < required:
            failed = True
        print(f"{titles[key]:<26} {actual:>5} / {required:<5} {verdict}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
