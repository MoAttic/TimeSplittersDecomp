"""Unit tests for .githooks/commit-msg."""
import os
import subprocess
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOOK = os.path.join(ROOT, ".githooks", "commit-msg")


def run_hook(message, extra_env=None):
    env = {
        "PATH": os.environ.get("PATH", "/usr/bin:/bin"),
        "GIT_AUTHOR_NAME": "mo",
        "GIT_AUTHOR_EMAIL": "itsmoalawi@gmail.com",
        "GIT_COMMITTER_NAME": "mo",
        "GIT_COMMITTER_EMAIL": "itsmoalawi@gmail.com",
    }
    if extra_env:
        env.update(extra_env)
    with tempfile.NamedTemporaryFile("w", delete=False) as tf:
        tf.write(message)
        path = tf.name
    try:
        return subprocess.run([HOOK, path], env=env, capture_output=True, text=True)
    finally:
        os.unlink(path)


class CommitMsgHookTest(unittest.TestCase):
    def test_accepts_valid_conventional_subject(self):
        res = run_hook("feat(decomp): match eight prop routines across all versions\n")
        self.assertEqual(res.returncode, 0, res.stderr)

    def test_accepts_comments_and_scissors(self):
        msg = (
            "fix(gs): correct local memory layouts\n"
            "# Please enter the commit message\n"
            "# ------------------------ >8 ------------------------\n"
            "Co-Authored-By: Claude <noreply@anthropic.com>\n"
        )
        res = run_hook(msg)
        self.assertEqual(res.returncode, 0, res.stderr)

    def test_blocks_claude_coauthor(self):
        msg = (
            "feat(decomp): match prop routine\n\n"
            "Co-Authored-By: Claude Opus <noreply@anthropic.com>\n"
        )
        res = run_hook(msg)
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_generated_with_credit(self):
        msg = "feat(decomp): match prop routine\n\nGenerated with Claude Code\n"
        res = run_hook(msg)
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_second_human_coauthor(self):
        msg = "feat(decomp): match prop routine\n\nCo-Authored-By: Alice <alice@example.com>\n"
        res = run_hook(msg)
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_missing_scope(self):
        res = run_hook("feat: match prop routine\n")
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_non_conventional_subject(self):
        res = run_hook("Match prop routine\n")
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_two_sentences_in_subject(self):
        res = run_hook("feat(decomp): match prop. Also update docs\n")
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_overlong_subject(self):
        res = run_hook("feat(decomp): " + ("a" * 95) + "\n")
        self.assertNotEqual(res.returncode, 0)

    def test_blocks_multiple_authors_in_env(self):
        res = run_hook(
            "feat(decomp): match prop routine\n",
            {"GIT_AUTHOR_NAME": "mo, bob"},
        )
        self.assertNotEqual(res.returncode, 0)


if __name__ == "__main__":
    unittest.main()
