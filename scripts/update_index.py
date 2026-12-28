from pathlib import Path
from collections import defaultdict
from urllib.parse import quote, unquote
import re

ROOT = Path(".")
PROBLEMS_PATH = ROOT / "TABELA_PROBLEMAS.md"
README_PATH = ROOT / "README.md"
SCAN_DIRS = ["Contest", "Gyms", "Resolucoes"]

START_MARKER = "<!-- AUTO-INDEX:START -->"
END_MARKER = "<!-- AUTO-INDEX:END -->"

ACRONYMS = {"dp", "dfs", "bfs", "dsu", "bit", "lca", "fft", "gcd", "lcm", "mst", "scc", "kmp"}
MD_LINK_RE = re.compile(r"\[([^\]]+)\]\(([^)]+)\)")
EMPTY_VALUES = {"", "-", "—", "–"}


def format_tag(tag: str) -> str:
    if tag in ACRONYMS:
        return tag.upper()
    return tag.replace("-", " ").title()


def parse_tags(raw: str) -> list[str]:
    backticked = re.findall(r"`([^`]+)`", raw)
    if backticked:
        tags = [t.strip().strip(",").lower() for t in backticked if t.strip().strip(",")]
    else:
        tags = [t.strip().lower() for t in raw.split(",") if t.strip() and t.strip() not in EMPTY_VALUES]
    return sorted(set(tags))


def parse_problems() -> list[dict]:
    if not PROBLEMS_PATH.exists():
        return []

    problems = []
    for line in PROBLEMS_PATH.read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if not s.startswith("|") or not s.endswith("|"):
            continue

        cols = [c.strip() for c in s[1:-1].split("|")]
        if len(cols) < 4:
            continue
        if cols[0].lower() in {"questão", "questao", "nome", "problema"}:
            continue
        if all(set(c.replace(":", "").replace("-", "").strip()) == set() for c in cols):
            continue

        raw_question, platform, rating, raw_tags = cols[0], cols[1], cols[2], cols[3]
        raw_solution = cols[4] if len(cols) >= 5 else ""

        q_match = MD_LINK_RE.search(raw_question)
        if q_match:
            title, link = q_match.group(1).strip(), q_match.group(2).strip()
        else:
            title, link = raw_question, ""

        s_match = MD_LINK_RE.search(raw_solution)
        if s_match:
            solution_path = s_match.group(2).strip()
        else:
            cleaned = raw_solution.strip("`").strip()
            solution_path = "" if cleaned in EMPTY_VALUES else cleaned

        problems.append({
            "title": title,
            "link": link,
            "platform": "—" if platform in EMPTY_VALUES else platform,
            "rating": "" if rating in EMPTY_VALUES else rating,
            "tags": parse_tags(raw_tags),
            "solution": solution_path,
        })

    return problems


def infer_title_and_platform(path: Path) -> tuple[str, str]:
    rel = path.as_posix()
    rel_lower = rel.lower()

    if len(path.parts) >= 3:
        parent = path.parts[-2].replace("_", " ")
        title = f"{parent} - {path.stem}"
    else:
        title = path.stem

    platform = "Codeforces" if ("round_" in rel_lower or "div" in rel_lower) else "—"
    return title, platform


def sync_missing_cpp_files(problems: list[dict]) -> int:
    existing_paths = {
        unquote(p["solution"]).strip().lstrip("./").lower()
        for p in problems
        if p["solution"] and not p["solution"].startswith("http")
    }

    new_rows = []
    for folder in SCAN_DIRS:
        base = ROOT / folder
        if not base.exists():
            continue

        for cpp in sorted(base.rglob("*.cpp")):
            rel = cpp.as_posix()
            if rel.lower() in existing_paths:
                continue

            title, platform = infer_title_and_platform(cpp)
            encoded_rel = quote(rel, safe="/")
            new_rows.append(f"| {title} | {platform} | — | — | [`.cpp`]({encoded_rel}) |")
            problems.append({
                "title": title,
                "link": "",
                "platform": platform,
                "rating": "",
                "tags": [],
                "solution": rel,
            })
            existing_paths.add(rel.lower())

    if not new_rows:
        return 0

    if PROBLEMS_PATH.exists():
        content = PROBLEMS_PATH.read_text(encoding="utf-8").rstrip()
    else:
        content = (
            "# Tabela de Problemas Resolvidos\n\n"
            "| Questão | Plataforma | Rating | Tags | Solução |\n"
            "| :--- | :---: | :---: | :--- | :---: |"
        )

    PROBLEMS_PATH.write_text(f"{content}\n" + "\n".join(new_rows) + "\n", encoding="utf-8")
    return len(new_rows)


def sort_key(item: dict):
    rating_num = int(item["rating"]) if item["rating"].isdigit() else 99999
    return (rating_num, item["platform"].lower(), item["title"].lower())


def build_index(problems: list[dict]) -> str:
    by_tag = defaultdict(list)
    for p in problems:
        if p["tags"]:
            for tag in p["tags"]:
                by_tag[tag].append(p)
        else:
            by_tag["sem tag"].append(p)

    lines = [
        START_MARKER,
        f"## Índice por Tópico ({len(problems)} questões)",
        "",
    ]

    tags_sorted = sorted(t for t in by_tag if t != "sem tag")
    if "sem tag" in by_tag:
        tags_sorted.append("sem tag")

    if not tags_sorted:
        lines.append("_Nenhum problema registrado em `TABELA_PROBLEMAS.md` ainda._")
        lines.append(END_MARKER)
        return "\n".join(lines)

    nav = [f"[{format_tag(t)} ({len(by_tag[t])})](#{t.replace(' ', '-')})" for t in tags_sorted]
    lines.append(" · ".join(nav))
    lines.append("")

    for tag in tags_sorted:
        lines.append(f"### {format_tag(tag)}")
        lines.append("| Questão | Plataforma | Rating | Solução |")
        lines.append("| :--- | :---: | :---: | :---: |")

        for p in sorted(by_tag[tag], key=sort_key):
            safe_title = p["title"].replace("|", "\\|")
            q_col = f"[{safe_title}]({p['link']})" if p["link"] else safe_title
            r_col = p["rating"] if p["rating"] else "—"
            if p["solution"]:
                sol_url = p["solution"] if p["solution"].startswith("http") else quote(p["solution"], safe="/")
                sol_col = f"[`.cpp`]({sol_url})"
            else:
                sol_col = "—"
            lines.append(f"| {q_col} | {p['platform']} | {r_col} | {sol_col} |")

        lines.append("")

    lines.append(END_MARKER)
    return "\n".join(lines)


def update_readme(index_md: str) -> None:
    if README_PATH.exists():
        content = README_PATH.read_text(encoding="utf-8")
    else:
        content = "# Maratona UNIOESTE Foz\n\n"

    if START_MARKER in content and END_MARKER in content:
        before = content.split(START_MARKER)[0]
        after = content.split(END_MARKER, 1)[1]
        new_content = f"{before}{index_md}{after}"
    else:
        sep = "\n\n" if content and not content.endswith("\n\n") else ""
        new_content = f"{content.rstrip()}{sep}{index_md}\n"

    README_PATH.write_text(new_content, encoding="utf-8")


def main() -> None:
    problems = parse_problems()
    added = sync_missing_cpp_files(problems)
    update_readme(build_index(problems))
    print(f"Adicionadas {added} novas questões. README atualizado com {len(problems)} questões.")


if __name__ == "__main__":
    main()