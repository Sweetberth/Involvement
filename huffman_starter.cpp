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

/*step4 is you rs to figure out i did the math*/
string solveStep5() {
    ifstream file("s5_freq.txt");
    map<int, ll> freqMap; // Creates a sorted dictionary pairing each ASCII number (int) with how often it appears (ll). Because it's a map, it automatically keeps the characters sorted from smallest ASCII number to largest.
    string line;//A temporary variable to hold one line of the file at a time.
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);//Turns that single line into a reading stream so C++ can easily pull numbers out of it.
        int ascii; ll freq;//Creates two temporary variables for the ASCII code and its count.
        if (iss >> ascii >> freq) freqMap[ascii] = freq;//• Reads the two numbers and saves them in freqMap.



/*step4 is you rs to figure out i did the math*/
string solveStep5() {
    ifstream file("s5_freq.txt");
    map<int, ll> freqMap; // Creates a sorted dictionary pairing each ASCII number (int) with how often it appears (ll). Because it's a map, it automatically keeps the characters sorted from smallest ASCII number to largest.
    string line;//A temporary variable to hold one line of the file at a time.
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);//Turns that single line into a reading stream so C++ can easily pull numbers out of it.
        int ascii; ll freq;//Creates two temporary variables for the ASCII code and its count.
        if (iss >> ascii >> freq) freqMap[ascii] = freq;//• Reads the two numbers and saves them in freqMap.

}

    // Min-heap stores: {frequency, node_id, letters_in_this_group}
    using Node = tuple<ll, int, string>; //Gives the nickname Node to a bundle of three things: {frequency, id, letters_string}
    priority_queue<Node, vector<Node>, greater<Node>> pq;//Creates a min-heap named pq that always keeps the smallest Node at the top (comparing frequency first, and breaking ties using id).
    map<char, string> codes;//Creates a sorted dictionary that will store each character's finished binary code (like 'A' -> "0").
    int nextId = 0;//A counter starting at 0 to give every leaf and merged parent a unique ID number (following Ineza's Rule).

    // 1. Add each character (std::map gives them in increasing ASCII order)
    for (auto [ascii, freq] : freqMap) {//  Loops through freqMap in increasing ASCII order.
        pq.push({freq, nextId++, string(1, char(ascii))});
        /*
	char(ascii) turns the ASCII number into an actual character (like 65 \(\rightarrow \) 'A').
	string(1, ...) turns that single character into a 1-letter string ("A").
	nextId++ gives it the next ID (0, 1, 2...) and then adds 1 to nextId for the next item.
	pq.push(...) drops the bundle into the min-heap.
*/
    }

    // 2. Merge the two smallest until 1 remains
    while (pq.size() > 1) {
        auto [f1, id1, s1] = pq.top(); pq.pop(); // First = left (0),Takes out the smallest group (this becomes the left child).
        auto [f2, id2, s2] = pq.top(); pq.pop(); // Second = right (1),Takes out the second-smallest group (this becomes the right child).

        for (char c : s1) codes[c] = "0" + codes[c];//Adds '0' to the front of the binary code for every letter in the first (left) group.
        for (char c : s2) codes[c] = "1" + codes[c];//Adds '1' to the front of the binary code for every letter in the second (right) group.

        pq.push({f1 + f2, nextId++, s1 + s2});   // Join both strings with "+", Combines their frequencies (f1 + f2), assigns the next unused ID (nextId++), joins their letter strings together (s1 + s2), and puts the new merged group back into pq.
    }

    // 3. Join all codes in increasing ASCII order
    string answer = "";
    for (auto [c, code] : codes) answer += code;//Loops through codes (which std::map keeps sorted in increasing ASCII order) and joins every code onto answer.
    return answer;
}

//string solveStep5()  { /* s5_freq.txt            */ return ""; }
string solveStep6()  { /* clue2_frequency_scroll.txt (in clue2.zip) */ return ""; }
string solveStep7()  { /* s7_freq.txt            */ return ""; }
string solveStep8()  { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9()  { /* s9_bits.txt            */ return ""; }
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
