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
    return (unsigned char)a.first < (unsigned char)b.first; // Smaller ASCII first
}
string solveStep1()  { /* s1_text.txt 
               */ 
            
    ifstream file("s1_text.txt");
   

    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

//istreambuf_iterator<char>(file): Creates an iterator pointing to the  first character in the file stream.
//istreambuf_iterator<char>(): Creates an  iterator which marks where the file ends.
// Reads then closes ther file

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

    cout << "Total characters: " << text.length() << endl;       // Expected: 223
    cout << "Different characters: " << counts.size() << endl;    // Expected: 29
    cout << "Space count: " << counts[' '] << endl;               // Expected: 40
    cout << "First three: '" << ranked_string.substr(0, 3) << "'" << endl; // Expected: ' ea'
    // cout << "\nFinal Answer:\n" << ranked_string << endl;

    return ranked_string;

}
//    }//Driver Esther
string decodeFile(const string& path) {
    vector<string> parts = partsOf(path); // parts[0] = Part A, parts[1] = Part B
    
    unordered_map<string, char> table;
    istringstream partA(parts[0]); //turns text into a reading line so the codecan easily grab one number and one word at a time.
    int ascii;
    string code;
    //2 temporary variables to hold each ASCII number and its matching binary code.
    while (partA >> ascii >> code) {//reading one integer (ascii) and one string (code) per line until it reaches the end of Part A.
        table[code] = char(ascii);
        //converts the integer ascii into its actual character (char(69) \(\rightarrow \) 'E') and stores it in table under the key code.

    }

    string bits = onlyBits(parts[1]); // cuts off all newlines and spaces 
    string answer = "", current = "";
    for (char b : bits) {//Loops through every single '0' and '1' in bits from left to right.
        current += b;//  Appends the newest bit onto the end of current.
        if (table.count(current)) {//Checks whether current matches any binary code stored in table.
            answer += table[current];//Looks up the character for that matching code and adds it to answer.
            current = "";// back to an empty string so it can start building the bit code for the next character.
        }
    }
    return answer;
}
/*translates a binary file 
(containing an ASCII-to-bits codebook and
 a binary message) back into human-readable text.*/

string solveStep2(){ 
        return decodeFile("s2_table.txt");
}

string solveStep3()  { /* clue1_codebook.txt     */ return decodeFile("clue1_codebook.txt"); }
string solveStep4() {
    ifstream file("s4_queue.txt");
    priority_queue<pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> pq;

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue; // Skip the '#' comment line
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

string solveStep5()  { /* s5_freq.txt            */ return ""; }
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
