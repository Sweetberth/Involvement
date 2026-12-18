// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ___Esther___________________  &  ______Sweatbert________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

 bool comparePairs(pair<char, int> a, pair<char, int> b) {
    if (a.second != b.second) {
        return a.second > b.second; 
    }
    return (unsigned char)a.first < (unsigned char)b.first;
}

//driver Esther
string solveStep1()  { /* s1_text.txt 
               */ 
            
    ifstream file("s1_text.txt");
   

    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();


    while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) {
    text.pop_back();
    }
    map<char, int> counts;
    for (char c : text) {
        counts[c]++;
    }

    vector<pair<char, int>> sorted_chars(counts.begin(), counts.end());
   
    sort(sorted_chars.begin(), sorted_chars.end(), comparePairs);


    string ranked_string = "";
    for (const auto& p : sorted_chars) {
        ranked_string += p.first;
    }

    cout << "Total characters: " << text.length() << endl;
    cout << "Different characters: " << counts.size() << endl;
    cout << "Space count: " << counts[' '] << endl;
    cout << "First three: '" << ranked_string.substr(0, 3) << "'" << endl;

    return ranked_string;

}

string decodeFile(const string& path) {
    vector<string> parts = partsOf(path); 
<<<<<<< HEAD
=======
<<<<<<< HEAD
=======
>>>>>>> temp-fix
    
>>>>>>> 37c1114 (step5)
    unordered_map<string, char> table;
    istringstream partA(parts[0]); 
    int ascii;
    string code;
<<<<<<< HEAD
=======
<<<<<<< HEAD
   
=======
>>>>>>> 37c1114 (step5)
>>>>>>> temp-fix
    while (partA >> ascii >> code) {
        table[code] = char(ascii);

    }

    string bits = onlyBits(parts[1]); 
    string answer = "", current = "";
    for (char b : bits) {
        current += b;
        if (table.count(current)) {
            answer += table[current];
<<<<<<< HEAD
            current="";
=======
<<<<<<< HEAD
            current = "";
        }
=======
            current="";
>>>>>>> 37c1114 (step5)
>>>>>>> temp-fix
    }
}
    return answer;
}


//driver Esther
string solveStep2(){ 
        return decodeFile("s2_table.txt");
}

<<<<<<< HEAD
string solveStep3()  { /* clue1_codebook.txt     */
     return decodeFile("clue1_codebook.txt"); }
=======
<<<<<<< HEAD
//driver Esther
string solveStep3()  { /* clue1_codebook.txt     */ 
    return decodeFile("clue1_codebook.txt"); }


//driver: Nene.

string solveStep3()  { /* clue1_codebook.txt     */
     return decodeFile("clue1_codebook.txt"); }

string solveStep4() {
    istringstream in(readFile("s4_queue.txt"));
    priority_queue<pair<int, char>,
                   vector<pair<int, char>>,
                   greater<pair<int, char>>> pq;

    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        int num;
        char letter;
        if (iss >> num >> letter) {
            pq.push({num, letter});
        }
    }

    string answer = "";
    while (!pq.empty()) {
        answer += pq.top().second;
        pq.pop();
    }
    return answer;
}
void collectCodes(int id, const vector<int>& leftChild, const vector<int>& rightChild,
                  const vector<int>& leafAscii, string path, map<int, string>& codes) {
    if (leftChild[id] == -1) { // Reached a leaf (no children)
        codes[leafAscii[id]] = path.empty() ? "0" : path;
        return;
    }
    collectCodes(leftChild[id], leftChild, rightChild, leafAscii, path + "0", codes);
    collectCodes(rightChild[id], leftChild, rightChild, leafAscii, path + "1", codes);
}
//Driver Esther
string solveStep5() {/* s5_freq.txt            */
    
    istringstream in(readFile("s5_freq.txt"));
    map<int, ll> freqMap;
    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        int ascii; ll freq;
        if (iss >> ascii >> freq) freqMap[ascii] = freq;
    }

    vector<int> leftChild, rightChild, leafAscii;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;

    for (auto [ascii, freq] : freqMap) {
        int id = leftChild.size();
        leftChild.push_back(-1);
        rightChild.push_back(-1);
        leafAscii.push_back(ascii);
        pq.push({freq, id});
    }

    while (pq.size() > 1) {
        auto [f1, id1] = pq.top(); pq.pop(); 
        auto [f2, id2] = pq.top(); pq.pop(); 

        int parentId = leftChild.size();
        leftChild.push_back(id1);
        rightChild.push_back(id2);
        pq.push({f1 + f2, parentId});
    }
    map<int, string> codes;
    collectCodes(pq.top().second, leftChild, rightChild, leafAscii, "", codes);

    string answer = "";
    for (auto [ascii, code] : codes) {
        answer += code;
    }
    return answer;
}
  

// driver: Nene.
string solveStep6() {

    vector<string> parts = partsOf("clue2/clue2_frequency_scroll.txt");
    map<int, ll> freqMap;
    istringstream in(parts[0]);

    int ascii;
    ll freq;

    while (in >> ascii >> freq) {
        freqMap[ascii] = freq;
    }

    vector<int> leftChild, rightChild, leafAscii;
    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    for (auto [ascii, freq] : freqMap) {
        int id = leftChild.size();
        leftChild.push_back(-1);
        rightChild.push_back(-1);
        leafAscii.push_back(ascii);

        pq.push({freq, id});
    }

    while (pq.size() > 1) {
        auto [f1, id1] = pq.top();
        pq.pop();

        auto [f2, id2] = pq.top();
        pq.pop();

        int parentId = leftChild.size();
        leftChild.push_back(id1);
        rightChild.push_back(id2);
        leafAscii.push_back(-1);
        pq.push({f1 + f2, parentId});
    }

    int root = pq.top().second;
    string bits = onlyBits(parts[1]);
    string answer = "";
    int cur = root;

    for (char b : bits) {
        if (b == '0') {
            cur = leftChild[cur];
        }else {
            cur = rightChild[cur];
        }

        if (leftChild[cur] == -1) {
            answer += char(leafAscii[cur]);
            cur = root;
        }
    }

    return answer;
}

string serializeTree(int id, const HuffTree& t) {
    if (t.leftChild[id] == -1) {
        return "1" + bitset<8>(t.leafAscii[id]).to_string();
    }
    return "0" + serializeTree(t.leftChild[id], t)
               + serializeTree(t.rightChild[id], t);
}

string solveStep7() {
    istringstream in(readFile("s7_freq.txt"));
    HuffTree tree = buildTreeFromStream(in);
    return serializeTree(tree.root, tree);
}
int deserializeNode(const string& bits, size_t& idx, HuffTree& t) {
    int id = t.leftChild.size();
    t.leftChild.push_back(-1);
    t.rightChild.push_back(-1);
    t.leafAscii.push_back(-1);

    char flag = bits[idx++];
    if (flag == '1') {
        int ascii = stoi(bits.substr(idx, 8), nullptr, 2);
        idx += 8;
        t.leafAscii[id] = ascii;
    } else {
        int leftId = deserializeNode(bits, idx, t);
        int rightId = deserializeNode(bits, idx, t);
        t.leftChild[id] = leftId;
        t.rightChild[id] = rightId;
    }
    return id;
}

HuffTree deserializeTree(const string& treeBits) {
    HuffTree t;
    size_t idx = 0;
    if (!treeBits.empty()) {
        t.root = deserializeNode(treeBits, idx, t);
    }
    return t;
}



    string solveStep8() {
    vector<string> parts = partsOf("clue3/clue3_tree_map.txt");

    string treeBits = onlyBits(parts[0]);
    HuffTree tree = deserializeTree(treeBits);

    int charCount = stoi(parts[1]);

    string msgBits = onlyBits(parts[2]);
    return decodeWithTree(tree, msgBits).substr(0, charCount);
}
string packBitsToBytes(const string& bits) {
    string bytes = "";
    for (size_t i = 0; i < bits.size(); i += 8) {
        unsigned char byte = 0;
        for (size_t j = 0; j < 8; ++j) {
            byte <<= 1;
            if (i + j < bits.size() && bits[i + j] == '1') {
                byte |= 1;
            }
        }
        bytes += char(byte);
    }
    return bytes;
}

string solveStep9() {
    istringstream in(readFile("s9_bits.txt"));
    string line, bits = "";
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        bits += onlyBits(line);
    }
    return packBitsToBytes(bits);
}
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}
