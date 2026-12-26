package main

import (
	"context"
	"fmt"

	chroma "github.com/amikos-tech/chroma-go/pkg/api/v2"
	"github.com/amikos-tech/chroma-go/pkg/embeddings"
	"google.golang.org/genai"
)

func searchInChroma(ctx context.Context, gemini *genai.Client, query string) error {
	// same model, task type and dimensions as the stored texts
	dim := int32(768)
	resp, err := gemini.Models.EmbedContent(ctx, "gemini-embedding-001", genai.Text(query),
		&genai.EmbedContentConfig{
			TaskType:             "SEMANTIC_SIMILARITY",
			OutputDimensionality: &dim,
		})
	if err != nil {
		return fmt.Errorf("embed query: %w", err)
	}

	db, err := chroma.NewHTTPClient(chroma.WithBaseURL("http://localhost:8000"))
	if err != nil {
		return fmt.Errorf("chroma client: %w", err)
	}
	defer db.Close()

	col, err := db.GetOrCreateCollection(ctx, "codeEdx-chroma-db-demo",
		chroma.WithHNSWSpaceCreate(embeddings.COSINE))
	if err != nil {
		return fmt.Errorf("collection: %w", err)
	}

	results, err := col.Query(ctx,
		chroma.WithQueryEmbeddings(embeddings.NewEmbeddingFromFloat32(resp.Embeddings[0].Values)),
		chroma.WithNResults(2),
	)
	if err != nil {
		return fmt.Errorf("query: %w", err)
	}

	fmt.Println("Query:", query)
	for _, doc := range results.GetDocumentsGroups()[0] {
		fmt.Println("-", doc.ContentString())
	}
	return nil
}