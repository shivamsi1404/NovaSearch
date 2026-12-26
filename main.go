package main

import (
	"context"
	"log"
	"os"
	"fmt"
	"strings"

	"google.golang.org/genai"
	
)

func main() {
	ctx := context.Background()

	// Colab's userdata.get() becomes an environment variable
	apiKey := os.Getenv("GOOGLE_API_KEY")
	if apiKey == "" {
		log.Fatal("GOOGLE_API_KEY not found. Set it with: export GOOGLE_API_KEY=...")
	}

texts := []string{
	"Which movie has the best time travel story?",
	"Can you suggest a good film about travelling through time?",
	"Who is the most powerful wizard in fantasy novels?",
	"Which fictional sorcerer has the strongest magic?",
	"The hero defeated the villain.",
	"The bad guy was beaten by the protagonist.",
	"Batman drove through the streets of Gotham.",
	"A bat flew out of the dark cave.",
}
	client, err := genai.NewClient(ctx, &genai.ClientConfig{
		APIKey:  apiKey,
		Backend: genai.BackendGeminiAPI,
	})
	if err != nil {
		log.Fatalf("create genai client: %v", err)
	}

dim := int32(768) // default is 3072

// Python takes a list of strings; Go needs []*genai.Content
contents := make([]*genai.Content, len(texts))
for i, t := range texts {
	contents[i] = genai.NewContentFromText(t, genai.RoleUser)
}

result, err := client.Models.EmbedContent(ctx, "gemini-embedding-001", contents,
	&genai.EmbedContentConfig{
		TaskType:             "SEMANTIC_SIMILARITY",
		OutputDimensionality: &dim,
	})
if err != nil {
	log.Fatalf("embed content: %v", err)
}

for i, text := range texts {
	embedding := result.Embeddings[i].Values

	fmt.Println("Text:", text)
	fmt.Println("Embedding length:", len(embedding))
	fmt.Println("Embeddings:", embedding)
	fmt.Println(strings.Repeat("-", 50))
}

if err := storeInChroma(ctx, texts, result.Embeddings); err != nil {
		log.Fatal(err)
	}
	fmt.Println("Stored", len(texts), "embeddings in Chroma")

if err := searchInChroma(ctx, client, "time travel"); err != nil {
		log.Fatal(err)
	}

}