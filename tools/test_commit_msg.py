"""Unit tests for tools/commit_msg.py, which .githooks/commit-msg runs: python3 -I tools/test_commit_msg.py"""
import contextlib
import io
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from commit_msg import main  # noqa: E402

HOOK = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), ".githooks", "commit-msg")
MO = {"GIT_AUTHOR_NAME": "mo", "GIT_AUTHOR_EMAIL": "mo@example.org",
      "GIT_COMMITTER_NAME": "mo", "GIT_COMMITTER_EMAIL": "mo@example.org"}


def refused(message, extra_env=None):
    """What the hook says to a message, empty when it takes it."""
    said = io.StringIO()
    with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stderr(said):
        path = os.path.join(folder, "message")
        with open(path, "w", encoding="utf-8") as f:
            f.write(message)
        code = main(["commit_msg.py", path], {**MO, **(extra_env or {})})
    assert (code != 0) == (said.getvalue() != "")
    return said.getvalue()


class CommitMsgHookTest(unittest.TestCase):
    def test_accepts_valid_conventional_subject(self):
        self.assertEqual(refused("feat(decomp): match eight prop routines across all versions\n"), "")

    def test_accepts_comments_and_scissors(self):
        self.assertEqual(refused(
            "fix(gs): correct local memory layouts\n"
            "# Please enter the commit message\n"
            "# ------------------------ >8 ------------------------\n"
            "Co-Authored-By: Clau" "de <noreply@anthropic.com>\n"
        ), "")

    def test_accepts_a_subject_of_100_characters(self):
        self.assertEqual(refused("feat(decomp): " + "a" * 86 + "\n"), "")

    def test_refuses_each_fault_by_its_name(self):
        good = "feat(decomp): match prop routine\n\n"
        for message, said in {
            "": "empty commit message",
            "# a comment\n": "empty commit message",
            "feat: match prop routine\n": "subject must match 'x(y): short sentence'",
            "Match prop routine\n": "subject must match 'x(y): short sentence'",
            "feat(decomp): match prop. Also update docs\n": "subject must be a single short sentence",
            "feat(decomp): " + "a" * 87 + "\n": "subject exceeds 100 characters (101)",
            good + "Co-Authored-By: Clau" "de Opus<noreply@anthropic.com>\n": "co-author and attribution trailers are blocked",
            good + "Co-Authored-By: Alice <alice@example.com>\n": "co-author and attribution trailers are blocked",
            good + "Generated with Clau" "de Code\n": "AI credits and attribution are blocked",
        }.items():
            with self.subTest(message=message):
                self.assertIn(said, refused(message))

    def test_refuses_more_than_one_author(self):
        for name in MO:
            with self.subTest(name=name):
                self.assertIn("single human author only (mo, bob)", refused("feat(decomp): match\n", {name: "mo, bob"}))

    def test_refuses_no_message_file(self):
        with contextlib.redirect_stderr(io.StringIO()) as said:
            self.assertEqual(main(["commit_msg.py"], MO), 1)
        self.assertIn("missing commit message file", said.getvalue())

    def test_the_hook_runs_this_check(self):
        with open(HOOK, encoding="utf-8") as f:
            self.assertEqual(f.read().splitlines()[-1], 'exec python3 -I "$(dirname "$0")/../tools/commit_msg.py" "$@"')
        self.assertTrue(os.access(HOOK, os.X_OK))


if __name__ == "__main__":
    unittest.main()
