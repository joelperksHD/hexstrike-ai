# HexStrike AI — Multi-Session Context Sync

**Repo:** `joelperksHD/hexstrike-ai`  
**Active dev branch:** `claude/gifted-gauss-dyNNe`  
**Last updated:** 2026-05-28

---

## How to use this file

1. Share this file with every Claude Code session you open
2. Each session reads the whole file first to get context
3. At the end of each session, ask Claude to **append a summary of what was discussed/done** to the relevant section below
4. Save/push the updated file so the next session picks it up

---

## Project Overview

**HexStrike AI MCP v6.0** — AI-powered penetration testing framework.  
Exposes 150+ security tools and 12+ autonomous AI agents over the MCP protocol.  
Designed to work with Claude, GPT, Copilot as an MCP server.

**Core files:**
| File | Size | Purpose |
|------|------|---------|
| `hexstrike_server.py` | ~17,000 lines | Main MCP server |
| `hexstrike_mcp.py` | ~5,500 lines | MCP wrapper/client |
| `hexstrike-ai-mcp.json` | small | MCP config |
| `requirements.txt` | — | Python deps |

**Agents:** BugBounty, CTF Solver, CVE Intelligence, Exploit Generator, + 8 more

---

## Dev Rules

- All work → branch `claude/gifted-gauss-dyNNe`
- Push: `git push -u origin claude/gifted-gauss-dyNNe`
- Create draft PR after pushing if one doesn't exist
- Never push to master directly
- Open PR: https://github.com/joelperksHD/hexstrike-ai/pull/2

---

## Session Log

> Each session appends a dated entry below. Most recent at the top.

---

### Session — 2026-05-28 (Claude Code, claude/gifted-gauss-dyNNe)

**Discussed:**
- User asked for a shareable context/handoff file to sync all Claude sessions
- Created this file (`CONTEXT_HANDOFF.md`) as a multi-session sync document
- Committed and pushed to `claude/gifted-gauss-dyNNe`, opened draft PR #2

**Decisions made:** None yet — this was setup/orientation only

**Next steps / open questions:**
- User to fill in what was discussed in other sessions
- Paste those session summaries into the sections below

---

### Session — [DATE] ([which chat / tool])

**Discussed:**
```
[paste summary from that session here]
```

**Decisions made:**
```
[key decisions, approaches chosen]
```

**Next steps / open questions:**
```
[what still needs to be done]
```

---

### Session — [DATE] ([which chat / tool])

**Discussed:**
```
[paste summary from that session here]
```

**Decisions made:**
```
[key decisions, approaches chosen]
```

**Next steps / open questions:**
```
[what still needs to be done]
```
