"""The commit-msg hook: one conventional subject by one human author, `x(y): short sentence`, and no AI credit.

    python3 -I tools/commit_msg.py MESSAGE_FILE
"""
import os
import re
import sys

SCISSORS = "# ------------------------ >8 ------------------------"
SUBJECT = re.compile(r"[a-z][a-z0-9-]*\([a-z0-9._/-]+\): [A-Za-z0-9].*")
TRAILER = re.compile(r"^\s*(co-authored-by|co-committed-by|also-by|authored-by|generated-by|assisted-by|cl[a]ude-session)\s*:", re.I | re.M)
CREDIT = re.compile(r"cl[a]ude|anthropic|generated with|op[e]nai|chatg[p]t|codex|copil[o]t|gemini", re.I)
NOT_ONE_HUMAN = re.compile(r"cl[a]ude|anthropic|op[e]nai|codex|copil[o]t|gemini|[,;&]", re.I)
AUTHORS = ("GIT_AUTHOR_NAME", "GIT_AUTHOR_EMAIL", "GIT_COMMITTER_NAME", "GIT_COMMITTER_EMAIL")


def written(message):
    """The lines a commit keeps: none from the scissors on, and no comment."""
    lines = message.split("\n")
    if SCISSORS in lines:
        lines = lines[:lines.index(SCISSORS)]
    return [line for line in lines if not line.startswith("#")]


def refusal(message, env):
    """Why a message is refused, or None when it is good."""
    lines = written(message)
    subject = next((line for line in lines if line.strip()), None)
    if subject is None:
        return "empty commit message"
    if not SUBJECT.fullmatch(subject):
        return "subject must match 'x(y): short sentence'\n  got: " + subject
    if len(subject.encode()) > 100:
        return "subject exceeds 100 characters (%d)" % len(subject.encode())
    if re.search(r"\.\s+[A-Za-z0-9]", subject):
        return "subject must be a single short sentence"
    text = "\n".join(lines)
    if TRAILER.search(text):
        return "single author only; co-author and attribution trailers are blocked"
    if CREDIT.search(text):
        return "AI credits and attribution are blocked"
    for field in (env.get(name, "") for name in AUTHORS):
        if NOT_ONE_HUMAN.search(field):
            return "single human author only (%s)" % field
    return None


def main(argv, env):
    if len(argv) != 2 or not os.path.isfile(argv[1]):
        why = "missing commit message file"
    else:
        with open(argv[1], encoding="utf-8", errors="replace") as f:
            why = refusal(f.read(), env)
    if why:
        print("commit-msg: " + why, file=sys.stderr)
    return 1 if why else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv, os.environ))
