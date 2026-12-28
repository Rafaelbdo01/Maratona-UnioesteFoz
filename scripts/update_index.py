from pathlib import Path
from collections import defaultdict
from urllib.parse import quote
import re

ROOT = Path(".")
README_PATH = ROOT / "README.md"
START_MARKER = "<!-- AUTO-INDEX:START -->"
END_MARKER = "<!-- AUTO-INDEX:END -->"

IGNORE_DIRS = {".git", ".github", "scripts", ".vscode"}
ACRONYMS = {"dp", "dfs", "bfs", "dsu", "bit", "lca", "fft", "gcd", "lcm", "mst", "scc", "kmp"}

HEADER_RE = re.compile(
    r"^\s*//\s*(title|titulo|link|tags?|rating)\s*:\s*(.+?)\s*$",
    re.IGNORECASE,
)


def format_tag(tag: str) -> str:
    if tag in ACRONYMS:
        return tag.upper()
    return tag.replace("-", " ").title()


def parse_cpp(path: Path) -> dict:
    meta = {
        "title": path.stem,
        "link": "",
        "rating": "",
        "tags": [],
        "origin": path.parts[0] if len(path.parts) > 1 else "geral",
        "rel_path": path.as_posix(),
    }

    with path.open("r", encoding="utf-8", errors="ignore") as f:
        for _ in range(20):
            line = f.readline()
            if not line:
                break
            match = HEADER_RE.match(line)
            if not match:
                continue
            key, val = match.group(1).lower(), match.group(2).strip()
            if key in {"title", "titulo"}:
                meta["title"] = val
            elif key == "link":
                meta["link"] = val
            elif key == "rating":
                meta["rating"] = val
            elif key in {"tag", "tags"}:
                tags = [t.strip().lower() for t in val.split(",") if t.strip()]
                meta["tags"].extend(tags)

    meta["tags"] = sorted(set(meta["tags"]))
    return meta


def sort_key(item: dict):
    rating_num = int(item["rating"]) if item["rating"].isdigit() else 99999
    return (rating_num, item["origin"].lower(), item["title"].lower())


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
        lines.append("_Nenhum arquivo `.cpp` encontrado ainda._")
        lines.append(END_MARKER)
        return "\n".join(lines)

    # Sumário rápido com links para cada seção
    nav = []
    for tag in tags_sorted:
        anchor = tag.replace(" ", "-")
        nav.append(f"[{format_tag(tag)} ({len(by_tag[tag])})](#{anchor})")
    lines.append(" · ".join(nav))
    lines.append("")

    for tag in tags_sorted:
        lines.append(f"### {format_tag(tag)}")
        lines.append("| Questão | Origem | Rating | Arquivo |")
        lines.append("| :--- | :--- | :---: | :--- |")

        for p in sorted(by_tag[tag], key=sort_key):
            safe_title = p["title"].replace("|", "\\|")
            question_col = f"[{safe_title}]({p['link']})" if p["link"] else safe_title
            rating_col = p["rating"] if p["rating"] else "—"
            encoded_path = quote(p["rel_path"], safe="/")
            file_col = f"[`{p['rel_path']}`]({encoded_path})"
            lines.append(f"| {question_col} | `{p['origin']}` | {rating_col} | {file_col} |")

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
    cpp_files = [
        p for p in ROOT.rglob("*.cpp")
        if not any(part in IGNORE_DIRS for part in p.parts)
    ]
    problems = [parse_cpp(p) for p in cpp_files]
    update_readme(build_index(problems))
    print(f"README atualizado com {len(problems)} arquivos .cpp.")


if __name__ == "__main__":
    main()