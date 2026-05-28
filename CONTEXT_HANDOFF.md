# HexStrike AI — Session Handoff Context

**Date:** 2026-05-28  
**Repo:** `joelperksHD/hexstrike-ai` (remote: `joelperkshd/hexstrike-ai`)  
**Active branch:** `claude/gifted-gauss-dyNNe`  
**Base:** `main` (branch has no commits ahead of main yet — work is pending)

---

## What This Project Is

HexStrike AI MCP v6.0 — an AI-powered penetration testing framework exposing 150+ security tools and 12+ autonomous AI agents over the MCP (Model Context Protocol). It's designed to be used with AI assistants (Claude, GPT, Copilot) as an MCP server.

**Core files:**
- `hexstrike_server.py` — main MCP server (~17,000 lines)
- `hexstrike_mcp.py` — MCP wrapper/client (~5,500 lines)
- `hexstrike-ai-mcp.json` — MCP config
- `requirements.txt` — Python dependencies

---

## Recent Commit History (main)

```
8333779 Add MIT License
3326704 cve exploit gen update
8ca976f real world cve exploit gen fixed (removed sampling only shits)
07fe2e1 fixed issue 'CVEIntelligenceManager' object has no attribute 'analyze_cve_exploitability'
07d8805 5ire v0.14.0 not supported
d2d9bef readme fix
1f802bb readme update
dd4b643 leaksapi sponsor
57c014d fixed hakrawler, bcrypt and other issues
```

---

## Key Agents in the Framework

- BugBounty Agent
- CTF Solver Agent
- CVE Intelligence Agent
- Exploit Generator Agent
- + 8 more autonomous agents

---

## Dev Rules for This Session

- All work goes on branch `claude/gifted-gauss-dyNNe`
- Push with `git push -u origin claude/gifted-gauss-dyNNe`
- Create a draft PR after pushing if one doesn't exist
- Never push to main/master directly

---

## What Was Discussed (fill this in from your own session)

> **NOTE:** This file was generated at the start of a Claude Code session with no prior conversation history. If you are picking up mid-task, paste below what you've discussed or accomplished so far so other sessions can sync:

```
[paste your session summary here]
```

---

## How to Use This File

Share this file with any new Claude Code session by uploading it or pasting its contents. The receiving session should read it first, then ask you what you'd like to continue working on.
