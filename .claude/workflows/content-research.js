export const meta = {
  name: 'content-research',
  description: 'Read-only research for one Roads of Jade content or live-ops topic: plan dimensions, research, fact-check, German options catalog',
  whenToUse: 'From /content on the owner\'s opt-in. args: { "topic": "Lunar New Year event", "today": "YYYY-MM-DD", "dimensions": optional list of strings }. Changes nothing.',
  phases: [
    { title: 'Plan', detail: 'pick research dimensions for the topic' },
    { title: 'Research', detail: 'one agent per dimension, web plus repository' },
    { title: 'Verify', detail: 'skeptic pass on cited claims' },
    { title: 'Synthesize', detail: 'German options catalog with owner questions' },
    { title: 'Critique', detail: 'completeness critic and revision' },
  ],
}

const TOPIC = (typeof args === 'string' ? args : args && args.topic) || 'seasonal events'
const TODAY = (args && args.today) || 'unknown date'

const CONTEXT = `Roads of Jade is an independent PC MMORPG in Unreal Engine 5 by a very small team. From the repository root (your working directory) read docs/game.md, docs/roadmap.md, CLAUDE.md and, if present, docs/content-research.md (the earlier research catalog with owner questions) before you start. Key constraints: the server is authoritative; Traders, Hunters and Thieves share an open world with PvP; no combat or PvP power for money without a recorded owner decision; assets must be original or have documented rights; event tickets, lots and draws stay earned-only without a real-money path unless the owner records a legal decision; the audience of the first playtest plays in English, German and Polish. Today is ${TODAY}.
Read-only: change no file, branch, issue or PR. For web research load WebSearch with ToolSearch ("select:WebSearch"), prefer primary sources, put a source URL on every factual claim about real games, laws or studies, and never invent a source. Never propose recreating another game's names, characters, art, music or levels.`

const RESEARCH = {
  type: 'object',
  properties: {
    dimension: { type: 'string' }, summary: { type: 'string' },
    items: { type: 'array', items: { type: 'object', properties: {
      name: { type: 'string' }, what: { type: 'string' }, fit: { type: 'string' },
      effort: { type: 'string', enum: ['S', 'M', 'L', 'XL'] }, risks: { type: 'string' }, when: { type: 'string' },
      claims: { type: 'array', items: { type: 'object', properties: { claim: { type: 'string' }, source: { type: 'string' } }, required: ['claim', 'source'] } },
    }, required: ['name', 'what', 'fit', 'effort', 'risks', 'when', 'claims'] } },
    principles: { type: 'array', items: { type: 'string' } },
    open_questions: { type: 'array', items: { type: 'string' } },
    sources: { type: 'array', items: { type: 'object', properties: { title: { type: 'string' }, url: { type: 'string' } }, required: ['title', 'url'] } },
  },
  required: ['dimension', 'summary', 'items', 'principles', 'open_questions', 'sources'],
}
const PLAN = {
  type: 'object',
  properties: { dimensions: { type: 'array', items: { type: 'object', properties: {
    key: { type: 'string' }, prompt: { type: 'string' },
  }, required: ['key', 'prompt'] } } },
  required: ['dimensions'],
}
const VERDICTS = {
  type: 'object',
  properties: { verdicts: { type: 'array', items: { type: 'object', properties: {
    id: { type: 'integer' }, claim: { type: 'string' }, status: { type: 'string', enum: ['confirmed', 'refuted', 'unverified'] },
    evidence: { type: 'string' }, correction: { type: 'string' },
  }, required: ['id', 'claim', 'status', 'evidence'] } } },
  required: ['verdicts'],
}

phase('Plan')
let dims
if (args && Array.isArray(args.dimensions) && args.dimensions.length) {
  dims = args.dimensions.map((d, i) => ({ key: `d${i + 1}`, prompt: d }))
} else {
  const plan = await agent(`${CONTEXT}\n\nPlan research on the topic "${TOPIC}" for Roads of Jade. Return 3 to 6 independent research dimensions that together cover mechanics in comparable games, the Roads of Jade fit (caravans, towns, jobs, weather, setting), player psychology and fairness, production effort for a tiny team, UI, and legal or cultural risks where relevant. Each prompt must be self-contained.`, { label: 'plan', phase: 'Plan', schema: PLAN })
  dims = (plan && plan.dimensions) || []
}
// Keys must be unique so a dropped dimension is always reported; suffix the position.
dims = dims.map((d, i) => ({ ...d, key: `${i + 1}-${d.key}` }))
if (!dims.length) return `content-research: no research dimensions for "${TOPIC}"; nothing ran.`
log(`${dims.length} dimensions: ${dims.map(d => d.key).join(', ')}`)

const results = await pipeline(
  dims,
  d => agent(`${CONTEXT}\n\nTopic: ${TOPIC}\nDimension: ${d.prompt}\nReturn the most important items first.`, { label: `research:${d.key}`, phase: 'Research', schema: RESEARCH, model: 'sonnet' }),
  async (r, d) => {
    if (!r) return null
    // Every cited claim is checked, whatever the planner said; a claim the checker skips, or every
    // claim when it returns nothing, is marked unverified explicitly (matched by id, not by wording).
    // Position and item name win over fields the agent adds, so every claim keeps a unique id.
    const claims = (r.items || []).flatMap(i => (i.claims || []).map(c => ({ ...c, item: i.name }))).map((c, id) => ({ ...c, id }))
    if (!claims.length) return { key: d.key, research: r, verdicts: [] }
    const v = await agent(`${CONTEXT}\n\nYou are a skeptical fact checker. Try to refute each claim; open the cited source or find a better one. Give exactly one verdict per claim with its id.\n\nCLAIMS:\n${JSON.stringify(claims, null, 1)}`, { label: `verify:${d.key}`, phase: 'Verify', schema: VERDICTS })
    const given = v && Array.isArray(v.verdicts) ? v.verdicts : []
    const verdicts = claims.map(c => given.find(x => x.id === c.id) || { id: c.id, claim: c.claim, status: 'unverified', evidence: v ? 'the checker gave no verdict' : 'the checker returned no result' })
    return { key: d.key, research: r, verdicts }
  },
)
const packed = results.filter(Boolean)
const dropped = dims.filter((d, i) => !results[i]).map(d => d.key)
if (dropped.length) log(`No result from: ${dropped.join(', ')} (the catalog says so)`)

phase('Synthesize')
let doc = await agent(`${CONTEXT}\n\nWrite a German options catalog (informal "du") on "${TOPIC}" for the owner, in Markdown, from the research below only. Drop refuted claims or use their correction; mark unverified ones, every claim without a verdict, and any statement about a real game, law, study or culture that is not backed by a listed claim, "(ungeprüft)"; where the repository lacks a needed fact write exactly "Information nicht gefunden" and name it. Structure: Kurzfassung; First Principles step by step (player motive, fixed constraints, derived principles); options (2-5) each with mechanics, Roads of Jade angle, effort S/M/L/XL, risks, earliest gate; recommendation; owner questions as closed A/B/C questions with a marked recommendation; numbered sources. Missing dimensions: ${dropped.join(', ') || 'none'}.\n\nRESEARCH:\n${JSON.stringify(packed)}`, { label: 'synthesize', phase: 'Synthesize' })

if (!doc) return { topic: TOPIC, catalog: null, incomplete: 'the synthesis returned no result', dropped }

phase('Critique')
const critique = await agent(`${CONTEXT}\n\nCompleteness critic: list gaps, contradictions, unsupported claims, generic passages not specific to Roads of Jade, and unflagged legal or cultural risks in this catalog on "${TOPIC}", each with the exact fix. Numbered, most important first.\n\nCATALOG:\n${doc}\n\nRESEARCH:\n${JSON.stringify(packed)}`, { label: 'critic', phase: 'Critique' })
if (!critique) return { topic: TOPIC, catalog: doc, incomplete: 'the critic returned no result; the catalog is unreviewed', dropped }
const revised = await agent(`${CONTEXT}\n\nApply every fix of the critique to the catalog. Keep the structure and sources. Return only the full revised Markdown.\n\nCRITIQUE:\n${critique}\n\nCATALOG:\n${doc}`, { label: 'revise', phase: 'Critique' })
if (!revised) return { topic: TOPIC, catalog: doc, critique, incomplete: 'the revision returned no result; the catalog lacks the critique fixes', dropped }

return { topic: TOPIC, catalog: revised, critique, dropped }
