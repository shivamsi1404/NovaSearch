# NovaSearch

A small semantic search project in Go. It turns sentences into embeddings with Google Gemini, stores them in Chroma DB, and finds the sentences closest in meaning to a query.

## How it works

```
texts → Gemini embeddings (768 dims) → Chroma DB
query → Gemini embedding → nearest vectors → matching texts
```

Unlike keyword search, this matches on meaning, so different wording can still be found.

## Tech stack

- Go
- [Google Gen AI SDK](https://github.com/googleapis/go-genai) with `gemini-embedding-001`
- [Chroma](https://www.trychroma.com/) as the vector database (cosine distance)
- [chroma-go](https://github.com/amikos-tech/chroma-go) client

## Project structure

| File | Purpose |
|---|---|
| `main.go` | Creates the Gemini client, embeds the texts and runs the program |
| `chromadb.go` | Stores the embeddings in Chroma |
| `query.go` | Embeds a query and searches the collection |

## Prerequisites

- Go
- Docker
- A [Gemini API key](https://aistudio.google.com/apikey)

## Setup

```bash
git clone https://github.com/shivamsi1404/NovaSearch.git
cd NovaSearch
go mod download
```

Create a `.env` file in the project folder:

```
GOOGLE_API_KEY=your-key-here
```

## Run

Start Chroma in one terminal:

```bash
docker run --rm -p 8000:8000 -v "$(pwd)/chroma_db:/data" chromadb/chroma
```

In a second terminal (Linux or WSL):

```bash
set -a; source <(tr -d '\r' < .env); set +a
go run .
```

The first run may take a few minutes, as `chroma-go` downloads its default embedding model.

## Example output

After printing the embeddings, the program searches for `time travel`:

```
Stored 8 embeddings in Chroma
Query: time travel
- Can you suggest a good film about travelling through time?
- Which movie has the best time travel story?
```

The order of results may differ.

## Possible improvements

- Take the query from the command line
- Show the distance next to each result
- Reuse one Chroma client for storing and searching