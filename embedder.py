import sys
import os
import glob
import logging

# 1. Silence the Transformers environment
os.environ['TRANSFORMERS_VERBOSITY'] = 'error'
os.environ['HF_HUB_DISABLE_PROGRESS_BARS'] = '1'

# 2. Silence the specific Hugging Face Hub logger (This fixes the HF_TOKEN warning)
logging.getLogger("huggingface_hub").setLevel(logging.ERROR)

from sentence_transformers import SentenceTransformer

# Load the model
model = SentenceTransformer('all-MiniLM-L6-v2')

def generate_database_embeddings(input_file, output_file):
    with open(input_file, 'r', encoding='utf-8') as f:
        lines = f.readlines()

    with open(output_file, 'w', encoding='utf-8') as out_f:
        for line in lines:
            if '|' not in line: continue
            question, answer = line.strip().split('|', 1)
            
            # Embed the question
            embedding = model.encode(question)
            vector_str = ','.join(map(str, embedding))
            
            # Write to the new file
            out_f.write(f"{question}|{answer}|{vector_str}\n")
            
    print(f"Successfully generated embeddings for {input_file} -> {output_file}")

def embed_single_query(query):
    embedding = model.encode(query)
    print(','.join(map(str, embedding)))

if __name__ == "__main__":
    if len(sys.argv) > 1:
        # C++ is asking a live question
        embed_single_query(sys.argv[1])
    else:
        # Scanning for databases
        print("Scanning for text files...")
        
        # Grab EVERY .txt file in the folder
        all_text_files = glob.glob("*.txt")
        
        for input_file in all_text_files:
            # SAFETY CHECK: Skip this file if it's already an embedding file
            if "embeddings" in input_file:
                continue 
            
            # Create the output filename
            output_file = input_file.replace(".txt", "_embeddings.txt")
            
            # Run the neural network
            generate_database_embeddings(input_file, output_file)