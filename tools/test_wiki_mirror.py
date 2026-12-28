"""Unit tests for tools/wiki_mirror.py: python3 -I tools/test_wiki_mirror.py"""
import os
import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from wiki_mirror import TOKEN, mirror  # noqa: E402

DOCS = Path(__file__).resolve().parent.parent / "docs"
BANNER = "[![Overview](Artifacts/overview-us-2.0.svg)]"


def broken_links(wiki):
    pages = {p.stem for p in wiki.glob("*.md")}
    broken = []
    for page in wiki.glob("*.md"):
        for match in TOKEN.finditer(page.read_text(encoding="utf-8")):
            target = match.group("target")
            if match.group("code") or target.startswith(("http://", "https://", "#", "mailto:")):
                continue
            base = target.partition("#")[0]
            if base not in pages and not (not base.endswith(".md") and (wiki / base).is_file()):
                broken.append((page.name, target))
    return broken


class TreeMirrorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.wiki = Path(cls.temp.name)
        mirror(DOCS, cls.wiki)

    @classmethod
    def tearDownClass(cls):
        cls.temp.cleanup()

    def read(self, name):
        return (self.wiki / name).read_text(encoding="utf-8")

    def test_no_broken_links_and_flat_pages(self):
        self.assertEqual(broken_links(self.wiki), [])
        self.assertEqual([p for p in self.wiki.rglob("*.md") if p.parent != self.wiki], [])
        self.assertEqual(len(list(self.wiki.glob("*.md"))), len(list(DOCS.rglob("*.md"))))

    def test_home_heads_the_overview(self):
        self.assertTrue(self.read("Home.md").startswith("# TimeSplitters Decomp\n\n" + BANNER))
        self.assertIn("[Findings Index](Index)", self.read("Home.md"))
        self.assertTrue((self.wiki / "Artifacts" / "overview-us-2.0.svg").is_file())

    def test_sidebar_and_index(self):
        sidebar = self.read("_Sidebar.md")
        self.assertTrue(sidebar.startswith("- [Home](Home)\n- [Meta](Meta)\n- [GuardrailsBaseline](GuardrailsBaseline)\n"))
        self.assertIn("  - [Index](Index)\n", sidebar)
        listed = set(re.findall(r"^- \[(\w+)\]\(\1\):", self.read("Index.md"), re.M))
        self.assertEqual(listed, {p.stem for p in (DOCS / "Findings").glob("*.md")} - {"Index"})


class RewriteTests(unittest.TestCase):
    def run_mirror(self, files):
        with tempfile.TemporaryDirectory() as temp:
            docs, wiki = Path(temp, "docs"), Path(temp, "wiki")
            wiki.mkdir()
            for name, text in files.items():
                (docs / name).parent.mkdir(parents=True, exist_ok=True)
                (docs / name).write_text(text, encoding="utf-8")
            mirror(docs, wiki)
            return {p.name: p.read_text(encoding="utf-8") for p in wiki.glob("*.md")}

    def test_nested_links_take_flat_names(self):
        pages = self.run_mirror({
            "src/a/b.md": "[up](../../Home.md) [c](c.md#x) `v[0](y)`\n",
            "src/a/c.md": "",
            "Home.md": "[b](src/a/b.md)\n",
        })
        self.assertEqual(pages["src--a--b.md"], "[up](Home) [c](src--a--c#x) `v[0](y)`\n")
        self.assertEqual(pages["Home.md"], "[b](src--a--b)\n")

    def test_a_missing_target_stops_the_mirror(self):
        with self.assertRaisesRegex(ValueError, "broken link"):
            self.run_mirror({"Home.md": "[gone](Gone.md)\n"})

    def test_two_pages_of_one_name_stop_the_mirror(self):
        with self.assertRaisesRegex(ValueError, "is both"):
            self.run_mirror({"Home.md": "", "Findings/Home.md": ""})


if __name__ == "__main__":
    unittest.main()
