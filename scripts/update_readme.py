
from pathlib import Path
from collections import Counter
from urllib.parse import quote
import re

root = Path(__file__).resolve().parents[1]
problems = []

for folder in root.iterdir():
    match = re.match(r"^(\d+)-(.+)$", folder.name)

    if not folder.is_dir() or not match:
        continue

    solutions = sorted(folder.glob("*.cpp"))

    if not solutions:
        continue

    number = int(match.group(1))
    title = re.sub(
        r"(?<=[a-z0-9])(?=[A-Z])",
        " ",
        match.group(2)
    )

    difficulty = "Unknown"
    readme = folder / "README.md"

    if readme.exists():
        data = readme.read_text(encoding="utf-8")

        heading = re.search(
            r"^#\s+\d+[.)]?\s+(.+)$",
            data,
            re.MULTILINE
        )

        if heading:
            title = heading.group(1).strip()

        plain = data.replace("*", "").replace("`", "")

        level = re.search(
            r"Difficulty\s*:\s*(Easy|Medium|Hard)\b",
            plain,
            re.IGNORECASE
        )

        if level:
            difficulty = level.group(1).capitalize()

    explanation = folder / "explanation.md"

    problems.append({
        "number": number,
        "title": title,
        "difficulty": difficulty,
        "folder": quote(folder.name),
        "code": quote(solutions[0].name),
        "explained": explanation.exists()
    })

problems.sort(key=lambda p: p["number"])

counts = Counter(p["difficulty"] for p in problems)
total = len(problems)
explained = sum(p["explained"] for p in problems)

def progress(value, target):
    filled = min(20, int(value * 20 / target))
    return "█" * filled + "░" * (20 - filled)

stats = [
    "| Category | Problems | Distribution |",
    "|:---|:---:|:---|"
]

for label, emoji in [
    ("Easy", "🟢"),
    ("Medium", "🟡"),
    ("Hard", "🔴"),
    ("Unknown", "⚪")
]:
    if label == "Unknown" and not counts[label]:
        continue

    n = counts[label]
    percent = 100 * n / max(total, 1)

    stats.append(
        f"| {emoji} {label} | {n} | "
        f"`{progress(n, max(total, 1))}` "
        f"{percent:.1f}% |"
    )

stats.extend([
    f"| **Total** | **{total}** | |",
    f"| Documented explanations | {explained} | |",
    "",
    "### Milestone Progress",
    "",
    "| Goal | Progress | Status |",
    "|:---:|:---|:---|"
])

for goal in [50, 100, 250, 500, 750, 1000]:
    percent = min(100, 100 * total / goal)
    bar = progress(total, goal)

    stats.append(
        f"| {goal} | `{bar}` | {percent:.1f}% |"
    )

index = [
    "| No. | Problem | Difficulty | Solution | Explanation |",
    "|:---:|:---|:---:|:---:|:---:|"
]

icons = {
    "Easy": "🟢",
    "Medium": "🟡",
    "Hard": "🔴",
    "Unknown": "⚪"
}

for p in problems:
    folder = p["folder"]
    icon = icons[p["difficulty"]]
    title = p["title"].replace("|", r"\|")

    exp = (
        f"[Read]({folder}/explanation.md)"
        if p["explained"] else "—"
    )

    index.append(
        f"| {p['number']} | [{title}]({folder}/) | "
        f"{icon} {p['difficulty']} | "
        f"[C++]({folder}/{p['code']}) | {exp} |"
    )

main = root / "README.md"
content = main.read_text(encoding="utf-8")

def replace_section(text, name, lines):
    start = f"<!-- {name}_START -->"
    end = f"<!-- {name}_END -->"

    if text.count(start) != 1 or text.count(end) != 1:
        raise ValueError(f"Missing or duplicate markers: {name}")

    before, remaining = text.split(start, 1)
    _, after = remaining.split(end, 1)

    return (
        before + start + "\n\n" +
        "\n".join(lines) + "\n\n" + end + after
    )

content = replace_section(content, "STATS", stats)
content = replace_section(content, "PROBLEM_INDEX", index)

main.write_text(content, encoding="utf-8")

print(f"Successfully indexed {total} problems.")
