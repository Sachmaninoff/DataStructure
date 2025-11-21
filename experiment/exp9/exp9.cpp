#include<bits/stdc++.h>
using namespace std;
class Node{
    public:
    unsigned char ch;
    int freq;
    Node *left, *right;
    Node(unsigned char c, int f,Node *l = nullptr, Node *r = nullptr):ch(c), freq(f), left(l), right(r){}
    ~Node(){
        delete left;
        delete right;
    }
    bool isleaf(){
        return left == nullptr && right == nullptr;
    }
};
class compare{
    public:
    bool operator()(Node *a, Node *b) const {
        return a -> freq > b -> freq;
    }
};
class BitReader{
    private:
    ifstream &fin;
    unsigned char buffer;
    int cnt = 0;
    public:
    BitReader(ifstream &i):fin(i), buffer(0), cnt(0){}
    int readbit(){
        if(cnt == 0){
            int c = fin.get();
            if(c == EOF){
                return -1;
            }
            buffer = (unsigned char)c;
            cnt = 8;
        }
        cnt--;
        return (buffer >> cnt) & 1;
    }
    int readbyte(){
        return 0;
    }
};
class BitWriter{
private:
    ofstream &fout;
    unsigned char buffer;
    int cnt = 0;//the number of bits in buffer
public:
    BitWriter(ofstream &o):fout(o), buffer(0), cnt(0){}
    void writebit(int bit){
        cnt++;
        buffer = (buffer << 1) | (bit & 1);
        if(cnt == 8){
            fout.put((char)buffer);
            cnt = 0;
            buffer = 0;
        }
    }
    void writebits(const vector<unsigned char> &bits){
        for(auto b : bits){
            writebit(b == '0'? 0 : 1);
        }
    }
    void writebyte(unsigned char c){
        for(int i = 7; i >= 0; i--){
            writebit((c >> i) & 1);
        }
    }
    void flush(){
        if(cnt > 0){
            buffer <<= (8 - cnt);
            fout.put((char)buffer);
            buffer = 0;
            cnt = 0;
        }
        fout.flush();
    }
};
class HuffmanTree{
    public:
    Node* root = nullptr;
    vector<uint64_t> freq;//freq[i] -> frequence of unsigned char i
    vector<string> code;// code to key i
    HuffmanTree() : freq(256, 0), code(256, "") {}
    ~HuffmanTree(){

    }
    void countfreq(const vector<unsigned char> &data){//count the frequences of each key
        fill(freq.begin(), freq.end(), 0);
        for(auto x : data){
            freq[x]++;
        }
    }
    void buildtreefromfreq(){
        priority_queue<Node*, vector<Node*>, compare> pq;
        for(int i = 0; i < 256; i++){
            if(freq[i] > 0){
                pq.push(new Node((unsigned char)i, freq[i]));
            }
        }
        if(pq.empty()){
            root = nullptr;
            return;
        }
        if(pq.size() == 1){
            Node *temp = pq.top();
            pq.pop();
            root = new Node(0, temp -> freq, temp, nullptr);
            return;
        }
        while(pq.size() > 1){
            Node *a = pq.top();
            pq.pop();
            Node *b = pq.top();
            pq.pop();
            Node * father = new Node(0, a -> freq + b -> freq, a, b);
            pq.push(father);
        }
        root = pq.top();
        pq.pop();
    }
    void buildcode(){//set code to every key in the vector<string> code.
        if(!root){//the tree is empty
            return;
        }
        else if(root -> isleaf()){//the root is a leaf node
            code[root -> ch] = "0";
        }
        else{
            dfsbuildcode(root, "");
        }
    }
    void dfsbuildcode(Node *node, string path){
        if(node -> isleaf()){
            code[node -> ch] = path;
        }
        else{
            dfsbuildcode(node -> left, path + "0");
            dfsbuildcode(node -> right, path + "1");
        }
    }
    //void 
};
class HuffmanCompressor{
public:
    void compress(const string &infilename, const string &outfilename){
        ifstream fin(infilename, ios::binary);
        ofstream fout(outfilename, ios::binary);
        if(!fin){
            cout << "cannot open inputfile." << endl;
            return;
        }
        vector<unsigned char> data((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());
        uint64_t orig_size = data.size();
        HuffmanTree tree;
        tree.countfreq(data);
        tree.buildtreefromfreq();
        tree.buildcode();
        fout.write((char*)(&orig_size), sizeof(orig_size));
        for(int i = 0; i < 256; i++){
            uint64_t temp = tree.freq[i];
            fout.write((char*)(&temp), sizeof(temp));
        }
        BitWriter bw(fout);
        for(unsigned char c : data){
            const string  &bits = tree.code[c];
            for(char b : bits){
                bw.writebit(b - '0');
            }
        }
        bw.flush();
    }
};
class HuffmanDecompressor{
public:
    void decompress(const string &infilename, const string &outfilename){
        ifstream fin(infilename, ios::binary);
        ofstream fout(outfilename, ios::binary);
        uint64_t orig_size;
        fin.read((char*)(&orig_size), sizeof(orig_size));
        HuffmanTree tree;
        for(int i = 0; i < 256; i++){
            uint64_t temp;
            fin.read((char*)(&temp), sizeof(temp));
            tree.freq[i] = temp;
        }
        tree.buildtreefromfreq();
        tree.buildcode();
        BitReader br(fin);
        if(tree.root && tree.root -> left && tree.root -> right == nullptr && tree.root -> left -> isleaf()){
            unsigned char ch = tree.root -> left -> ch;
            for(uint64_t i = 0; i < orig_size; i++){
                fout.put((char)ch);
            }
            return;
        }
        uint64_t havewritten = 0;
        Node *current = tree.root;
        while(havewritten < orig_size){
            int bit = br.readbit();
            current = (bit == 0)? current -> left : current -> right;
            if(!current){
                return;
            }
            if(current -> isleaf()){
                fout.put((char)(current -> ch));
                havewritten++;
                current = tree.root;
            }
        }
    }
};

int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if(argc == 3){
        string infilename = argv[1], outfilename = argv[2];
        HuffmanCompressor().compress(infilename, outfilename);
        cout << "compressed " << infilename << " -> " << outfilename << endl;
    }
    else if(argc == 4 && (string)argv[1] == (string)"-d"){
        string infilename = argv[2], outfilename = argv[3];
        HuffmanDecompressor().decompress(infilename, outfilename);
        cout << "decompressed " << infilename << " -> " << outfilename << endl;
    }
    else{
        cout << "use: " << argv[0] << " input output       //compress\n";
        cout << "use: " << argv[0] << " -d input output    //decompress\n"; 
    }
    return 0;
}