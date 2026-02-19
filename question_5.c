#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct HuffmanNode {
    unsigned char ch;
    int freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;

typedef struct {
    HuffmanNode **data;
    int size;
    int capacity;
} MinHeap;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

/* ----------------- Huffman Node ----------------- */
typedef struct HuffmanNode {
    unsigned char ch;
    int freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;


MinHeap* createMinHeap(int capacity){
    MinHeap* heap = malloc(sizeof(MinHeap));
    heap->data = malloc(capacity * sizeof(HuffmanNode*));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap(HuffmanNode **a, HuffmanNode **b){
    HuffmanNode* temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(MinHeap* heap, int idx){
    int smallest = idx;
    int left = 2*idx + 1;
    int right = 2*idx + 2;

    if(left < heap->size && heap->data[left]->freq < heap->data[smallest]->freq)
        smallest = left;
    if(right < heap->size && heap->data[right]->freq < heap->data[smallest]->freq)
        smallest = right;
    if(smallest != idx){
        swap(&heap->data[smallest], &heap->data[idx]);
        heapify(heap, smallest);
    }
}

HuffmanNode* extractMin(MinHeap* heap){
    HuffmanNode* temp = heap->data[0];
    heap->data[0] = heap->data[heap->size-1];
    heap->size--;
    heapify(heap,0);
    return temp;
}

void insertHeap(MinHeap* heap, HuffmanNode* node){
    heap->size++;
    int i = heap->size -1;
    heap->data[i] = node;

    while(i && heap->data[i]->freq < heap->data[(i-1)/2]->freq){
        swap(&heap->data[i], &heap->data[(i-1)/2]);
        i = (i-1)/2;
    }
}

/* ----------------- Huffman Tree ----------------- */
HuffmanNode* createNode(unsigned char ch, int freq){
    HuffmanNode* node = malloc(sizeof(HuffmanNode));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

HuffmanNode* buildHuffmanTree(int freq[]){
    MinHeap* heap = createMinHeap(MAX_CHAR);
    for(int i=0;i<MAX_CHAR;i++)
        if(freq[i])
            insertHeap(heap, createNode((unsigned char)i, freq[i]));

    while(heap->size > 1){
        HuffmanNode *left = extractMin(heap);
        HuffmanNode *right = extractMin(heap);
        HuffmanNode *top = createNode('\0', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertHeap(heap, top);
    }
    HuffmanNode* root = extractMin(heap);
    free(heap->data);
    free(heap);
    return root;
}

/* ----------------- Free Tree ----------------- */
void freeTree(HuffmanNode* root){
    if(!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* ----------------- Generate Codes ----------------- */
void generateCodes(HuffmanNode* root, char* code, int depth, char codes[MAX_CHAR][MAX_CHAR]){
    if(!root) return;
    if(!root->left && !root->right){
        code[depth] = '\0';
        strcpy(codes[root->ch], code);
        return;
    }
    code[depth]='0';
    generateCodes(root->left, code, depth+1, codes);
    code[depth]='1';
    generateCodes(root->right, code, depth+1, codes);
}

/* ----------------- Compression ----------------- */
void writeBit(FILE* out, unsigned char* buffer, int* bitCount, char bit, long* totalBits){
    if(bit=='1') *buffer |= (1 << (7 - *bitCount));
    (*bitCount)++;
    (*totalBits)++;
    if(*bitCount==8){
        fwrite(buffer,1,1,out);
        *buffer=0;
        *bitCount=0;
    }
}

void compressFile(char* inputFile, char* outputFile, char codes[MAX_CHAR][MAX_CHAR], int freq[], long* totalBits){
    FILE* in = fopen(inputFile,"rb");
    FILE* out = fopen(outputFile,"wb");
    if(!in || !out){
        printf("Error opening files.\n");
        return;
    }

    // Write frequency table
    for(int i=0;i<MAX_CHAR;i++)
        fwrite(&freq[i], sizeof(int), 1, out);

    // Placeholder for totalBits
    long bitPos = ftell(out);
    long dummy=0;
    fwrite(&dummy,sizeof(long),1,out);

    unsigned char buffer=0;
    int bitCount=0;
    *totalBits=0;

    int c;
    while((c=fgetc(in))!=EOF){
        char* code = codes[c];
        for(int i=0; code[i]; i++)
            writeBit(out,&buffer,&bitCount, code[i], totalBits);
    }
    if(bitCount) fwrite(&buffer,1,1,out);

    // Write actual totalBits
    fseek(out, bitPos, SEEK_SET);
    fwrite(totalBits,sizeof(long),1,out);

    fclose(in);
    fclose(out);
}

/* ----------------- Decompression ----------------- */
void decompressFile(char* inputFile, char* outputFile){
    FILE* in = fopen(inputFile,"rb");
    FILE* out = fopen(outputFile,"wb");
    if(!in || !out){
        printf("Error opening files.\n");
        return;
    }

    int freq[MAX_CHAR];
    for(int i=0;i<MAX_CHAR;i++)
        fread(&freq[i], sizeof(int),1,in);

    long totalBits=0;
    fread(&totalBits,sizeof(long),1,in);

    HuffmanNode* root = buildHuffmanTree(freq);
    HuffmanNode* current = root;

    long bitsRead=0;
    int c;
    while(bitsRead < totalBits && (c=fgetc(in))!=EOF){
        for(int i=7;i>=0;i--){
            if(bitsRead >= totalBits) break;
            int bit = (c >> i) &1;
            if(bit) current = current->right;
            else current = current->left;

            if(!current->left && !current->right){
                fputc(current->ch,out);
                current=root;
            }
            bitsRead++;
        }
    }

    fclose(in);
    fclose(out);
    freeTree(root);
}

/* ----------------- Verify / Compare Files ----------------- */
int verifyFiles(char* original, char* decompressed){
    FILE* f1 = fopen(original, "rb");
    FILE* f2 = fopen(decompressed, "rb");
    if(!f1 || !f2){
        if(f1) fclose(f1);
        if(f2) fclose(f2);
        return 0;
    }

    int mismatch=0;
    int c1,c2;
    while(1){
        c1=fgetc(f1);
        c2=fgetc(f2);
        if(c1==EOF && c2==EOF) break;
        if(c1 != c2){ mismatch=1; break;}
    }

    fclose(f1);
    fclose(f2);
    return !mismatch;
}

/* ----------------- File Size ----------------- */
long getFileSize(char* filename){
    FILE* f=fopen(filename,"rb");
    if(!f) return -1;
    fseek(f,0,SEEK_END);
    long size=ftell(f);
    fclose(f);
    return size;
}

/* ----------------- Main Menu ----------------- */
int main(){
    int choice;
    char filename[256];
    char outputFile[256];

    do{
        printf("\n--- Huffman Log Compression ---\n");
        printf("1. Compress a log file\n");
        printf("2. Decompress a file\n");
        printf("3. Compare two files\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        getchar();

        switch(choice){
            case 1:
            {
                printf("Enter log file to compress: ");
                scanf("%255s", filename);
                strcpy(outputFile,"compressed.log");

                int freq[MAX_CHAR]={0};
                FILE* f = fopen(filename,"rb");
                if(!f){ printf("Error opening %s\n", filename); break;}
                int c;
                while((c=fgetc(f))!=EOF) freq[c]++;
                fclose(f);

                HuffmanNode* root = buildHuffmanTree(freq);
                char codes[MAX_CHAR][MAX_CHAR];
                char code[MAX_CHAR];
                for(int i=0;i<MAX_CHAR;i++) codes[i][0]='\0';
                generateCodes(root,code,0,codes);

                long totalBits;
                compressFile(filename,outputFile,codes,freq,&totalBits);

                long origSize = getFileSize(filename);
                long compSize = getFileSize(outputFile);
                printf("Compression complete.\nOriginal size: %ld bytes\nCompressed size: %ld bytes\nTotal bits encoded: %ld\n", origSize, compSize, totalBits);

                freeTree(root);
                break;
            }
            case 2:
            {
                printf("Enter file to decompress: ");
                scanf("%255s", filename);
                strcpy(outputFile,"decompressed.log");
                decompressFile(filename,outputFile);
                printf("Decompression complete. Output: %s\n", outputFile);

                break;
            }
            case 3:
            {
                char file1[256], file2[256];
                printf("Enter first file: ");
                scanf("%255s", file1);
                printf("Enter second file: ");
                scanf("%255s", file2);

                if(verifyFiles(file1, file2))
                    printf("Files match exactly.\n");
                else
                    printf("Files differ.\n");
                break;
            }
            case 4:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }while(choice!=4);

    return 0;
}
