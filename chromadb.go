package main

import (
	"context"
	"fmt"

	chroma "github.com/amikos-tech/chroma-go/pkg/api/v2"
	"github.com/amikos-tech/chroma-go/pkg/embeddings"
	"google.golang.org/genai"
)

func storeInChroma(ctx context.Context, texts []string, results []*genai.ContentEmbedding) error {
	// Create Chroma client (connects to the local server)
	client, err := chroma.NewHTTPClient(chroma.WithBaseURL("http://localhost:8000"))
	if err != nil {
		return fmt.Errorf("chroma client: %w", err)
	}
	defer client.Close()

	// Create a Chroma DB collection
	col, err := client.GetOrCreateCollection(ctx, "codeEdx-chroma-db-demo",
		chroma.WithHNSWSpaceCreate(embeddings.COSINE))
	if err != nil {
		return fmt.Errorf("collection: %w", err)
	}

	// Extract embeddings
	var ids []chroma.DocumentID
	var vectors []embeddings.Embedding
	for i, e := range results {
		ids = append(ids, chroma.DocumentID(fmt.Sprintf("id_%d", i)))
		vectors = append(vectors, embeddings.NewEmbeddingFromFloat32(e.Values))
	}

	// Store in Chroma
	err = col.Upsert(ctx,
		chroma.WithIDs(ids...),
		chroma.WithTexts(texts...),
		chroma.WithEmbeddings(vectors...),
	)
	if err != nil {
		return fmt.Errorf("store: %w", err)
	}

	println("Embedding saved successfully")
	return nil
}