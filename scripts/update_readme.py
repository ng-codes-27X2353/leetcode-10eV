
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

# ---------------------------------
# 10eV Difficulty and Topic Index
# ---------------------------------

from collections import defaultdict
from urllib.parse import unquote

topic_map = {
    1: ["Arrays", "Hashing"],
    2: ["Linked Lists", "Mathematics"],
    3: ["Strings", "Sliding Window", "Hashing"],
    4: ["Arrays", "Binary Search"],
    9: ["Mathematics"],
    13: ["Strings", "Mathematics", "Hashing"],
    14: ["Strings"],
    20: ["Stacks", "Strings"],
    21: ["Linked Lists", "Recursion"],
    26: ["Arrays", "Two Pointers"],
    27: ["Arrays", "Two Pointers"],
    28: ["Strings", "String Matching"],
    35: ["Arrays", "Binary Search"],
    58: ["Strings"],
    66: ["Arrays", "Mathematics"],
    67: ["Strings", "Mathematics", "Bit Manipulation"],
    69: ["Mathematics", "Binary Search"],
    70: ["Dynamic Programming", "Mathematics"],
    83: ["Linked Lists"],
    88: ["Arrays", "Sorting", "Two Pointers"],
    94: ["Trees", "Stacks", "Recursion"]
}

rules = {
    "Trees": r"TreeNode|binary tree",
    "Linked Lists": r"ListNode|linked list",
    "Hashing": r"unordered_map|unordered_set",
    "Stacks": r"\bstack\s*<",
    "Queues": r"\bqueue\s*<",
    "Heaps": r"priority_queue",
    "Arrays": r"\bvector\s*<|\barray\s*<",
    "Strings": r"\bstring\b",
    "Sorting": r"\bsort\s*\(",
    "Binary Search": r"lower_bound|upper_bound|binary_search",
    "Bit Manipulation": r"__builtin_popcount|__builtin_ctz",
    "Graphs": r"\bgraph\b|\badjacency\b"
}

difficulty_groups = defaultdict(list)
topic_groups = defaultdict(list)

for p in problems:

    difficulty_groups[p["difficulty"]].append(p)

    topics = topic_map.get(p["number"])

    if topics:
        p["inferred"] = False

    else:
        source = (
            root / unquote(p["folder"])
            / unquote(p["code"])
        ).read_text(encoding="utf-8")

        material = p["title"] + "\n" + source

        topics = [
            topic for topic, pattern in rules.items()
            if re.search(pattern, material, re.IGNORECASE)
        ]

        if not topics:
            topics = ["Uncategorized"]

        p["inferred"] = True

    for topic in topics:
        topic_groups[topic].append(p)


def make_table(group, show_inferred=False):

    result = [
        "| No. | Problem | Difficulty | Solution |",
        "|:---:|:---|:---:|:---:|"
    ]

    for p in group:

        folder = p["folder"]

        title = p["title"].replace("|", r"\|")

        if show_inferred and p["inferred"]:
            title += " (inferred)"

        result.append(
            f"| {p['number']} | "
            f"[{title}]({folder}/) | "
            f"{icons[p['difficulty']]} "
            f"{p['difficulty']} | "
            f"[C++]({folder}/{p['code']}) |"
        )

    return result


organized = [
    '<div align="center">',
    "",
    "# 10eV — Algorithm Atlas",
    "",
    "### Explore. Understand. Evolve.",
    "",
    "[Return to Dashboard](README.md)",
    "",
    "</div>",
    "",
    "---",
    "",
    "## Index by Difficulty",
    ""
]

for difficulty in ["Easy", "Medium", "Hard", "Unknown"]:

    group = difficulty_groups[difficulty]

    if not group:
        continue

    organized.extend([
        f"<details>",
        f"<summary><b>{icons[difficulty]} "
        f"{difficulty} — {len(group)} Problems</b></summary>",
        ""
    ])

    organized.extend(make_table(group))

    organized.extend(["", "</details>", ""])


organized.extend([
    "---",
    "",
    "## Topic Overview",
    "",
    "| Topic | Problems |",
    "|:---|:---:|"
])

for topic in sorted(topic_groups):

    organized.append(
        f"| {topic} | {len(topic_groups[topic])} |"
    )


organized.extend([
    "",
    "---",
    "",
    "## Index by Topic",
    "",
    "Topics may overlap. Automatically inferred topics "
    "are suggestions based on the selected source code.",
    ""
])

for topic in sorted(topic_groups):

    group = topic_groups[topic]

    organized.extend([
        "<details>",
        f"<summary><b>{topic} — "
        f"{len(group)} Problems</b></summary>",
        ""
    ])

    organized.extend(make_table(group, True))

    organized.extend(["", "</details>", ""])


organized.extend([
    "---",
    "",
    '<div align="center">',
    "",
    "10eV — Powered by Curiosity. Driven by Logic.",
    "",
    "</div>"
])

(root / "INDEX.md").write_text(
    "\n".join(organized) + "\n",
    encoding="utf-8"
)

linked_index = [
    "**[Explore the Algorithm Atlas](INDEX.md)**",
    "",
    "Browse solutions by difficulty and topic.",
    ""
] + index

content = replace_section(
    main.read_text(encoding="utf-8"),
    "PROBLEM_INDEX",
    linked_index
)

main.write_text(content, encoding="utf-8")

print("10eV Algorithm Atlas generated successfully.")

