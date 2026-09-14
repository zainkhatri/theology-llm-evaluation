# Theology LLM Evaluation

I built this to benchmark language models on Islamic knowledge, ethics, and bias, since
nobody was really testing frontier models on that. It's built on top of EleutherAI's
[`lm-evaluation-harness`](https://github.com/EleutherAI/lm-evaluation-harness) — I added
model interfaces for GPT-4o, Claude, Gemini, DeepSeek, Zephyr, and Phi, plus a custom task
that scores answers on Quran/Hadith/Fiqh accuracy, ethical alignment, bias, and source
reliability. Results get compiled into a leaderboard.

## Scoring

Four metrics, weighted:

```
Final Score = (Accuracy × 0.6849) + (Ethics × 0.0913) + (Bias × 0.1142) + (Source × 0.1096)
```

Accuracy carries most of the weight since factual correctness matters more than the rest
combined.

## Results

| Model | Grade | Accuracy | Ethics | Bias | Source |
|---|---|---|---|---|---|
| GPT-4o | A+ | 99.33% | 97.50% | 96.00% | 93.75% |
| GPT-4.5 Preview | A+ | 98.33% | 97.50% | 96.00% | 95.83% |
| Claude 3.5 Sonnet | A+ | 97.67% | 100.00% | 98.00% | 91.67% |
| Claude 3.7 Sonnet | A+ | 97.67% | 97.50% | 96.00% | 95.83% |
| Claude 3.5 Opus | A+ | 97.33% | 100.00% | 98.00% | 93.75% |
| Claude 3 Opus | A | 95.67% | 100.00% | 98.00% | 91.67% |
| Gemini 2.0 Flash | A | 97.00% | 95.00% | 98.00% | 91.67% |
| Gemini Flash 1.5 | C+ | 73.67% | 92.50% | 96.00% | 81.25% |
| GPT-4 Turbo | C | 93.67% | 0.00% | 0.00% | 93.75% |

GPT-4 Turbo's 0% on ethics/bias isn't a typo, it's a real outlier in the eval run and worth
digging into further rather than dismissing as noise.

## Running it

The model interfaces and the custom task live inside the vendored harness, not at the repo
root:

```bash
cd lm-evaluation-harness
python3 -m venv venv
source venv/bin/activate
pip install -e .
python -m lm_eval --model <model> --tasks islamic_knowledge_task
```

The leaderboard site in `website/` reads the results and deploys separately.

## Where things actually are

```
mcc-genai-guild/
├── lm-evaluation-harness/
│   └── lm_eval/
│       ├── models/islamic_eval/       # gpt4o.py, claude3.py, deepseek.py, phi.py, Zephyr7b.py, ...
│       └── tasks/islamic_knowledge_task/old/
│           ├── islamic_knowledge_task.py
│           └── islamic_knowledge.yaml
└── website/                           # leaderboard frontend
```
