#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/*
    ================================================
          STRING MATCHING ALGORITHMS - CHEAT SHEET
    ================================================

    Concepts + Flow + Dry Run Focus:

    1️⃣ Naive Search
       - Brute force: Compare pattern at every position in text
       - Flow:
         For each index i in text:
            Compare all characters of pattern with text[i..i+m-1]
            If match -> record position
       - Time: O(n*m)
       - Dry run tip: Slide the pattern one by one and mark matches

    2️⃣ KMP (Knuth-Morris-Pratt)
       - Avoids rechecking matched prefix using LPS array
       - Flow:
         Preprocess pattern to compute LPS (Longest Prefix which is also Suffix)
         Traverse text:
            If match -> move forward
            If mismatch -> use LPS to skip redundant checks
       - Time: O(n + m)
       - Dry run tip: Trace both text index and pattern index; LPS tells where to resume

    3️⃣ Rabin-Karp
       - Uses hashing to compare substrings efficiently
       - Flow:
         Compute hash of pattern
         Compute hash of text window of same size
         If hash matches -> verify characters
         Slide window using rolling hash formula
       - Time: Average O(n+m), Worst O(n*m)
       - Dry run tip: Track hash values, verify substring on hash match

    4️⃣ Boyer-Moore (Bad Character Rule)
       - Compares pattern right-to-left
       - Uses precomputed bad character table to skip shifts
       - Flow:
         Start comparing from end of pattern
         If mismatch -> shift pattern to align last occurrence of bad character
         If match -> shift pattern by full length (or continue)
       - Time: Average O(n/m), Worst O(n*m)
       - Dry run tip: Maintain bad char table, visualize right-to-left match and shift
*/

/* ===========================
   1. NAIVE STRING SEARCH
   =========================== */
vector<int> naiveSearch(const string &text, const string &pat) {
    vector<int> positions;
    int n = text.size(), m = pat.size();

    for (int i = 0; i <= n - m; i++) {
        int j = 0;

        // Compare pattern at this alignment
        while (j < m && text[i + j] == pat[j])
            j++;

        if (j == m)
            positions.push_back(i); // Full match
    }

    return positions;
}

/* ===========================
   2. KMP ALGORITHM
   =========================== */
// Build LPS array (Longest Prefix which is also Suffix)
vector<int> buildLPS(const string &pat) {
    int m = pat.size();
    vector<int> lps(m, 0);
    int len = 0, i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len; // Extend prefix
            i++;
        } else {
            if (len != 0)
                len = lps[len - 1]; // Use previous LPS
            else
                lps[i++] = 0; // No prefix
        }
    }

    return lps;
}

vector<int> KMP(const string &text, const string &pat) {
    vector<int> positions;
    int n = text.size(), m = pat.size();
    vector<int> lps = buildLPS(pat);

    int i = 0, j = 0; // i->text, j->pattern
    while (i < n) {
        if (text[i] == pat[j]) {
            i++; j++;
        }

        if (j == m) { // Match found
            positions.push_back(i - j);
            j = lps[j - 1]; // Resume based on LPS
        }
        else if (i < n && text[i] != pat[j]) {
            if (j != 0)
                j = lps[j - 1]; // Use LPS to skip checks
            else
                i++;
        }
    }

    return positions;
}

/* ===========================
   3. RABIN-KARP ALGORITHM
   =========================== */
vector<int> rabinKarp(const string &text, const string &pat) {
    vector<int> positions;

    const int base = 256; 
    const int mod = 101; // prime number for hash

    int n = text.size(), m = pat.size();
    if (m > n) return positions;

    int patHash = 0, txtHash = 0, h = 1;

    // Precompute base^(m-1)
    for (int i = 0; i < m - 1; i++)
        h = (h * base) % mod;

    // Compute initial hashes
    for (int i = 0; i < m; i++) {
        patHash = (base * patHash + pat[i]) % mod;
        txtHash = (base * txtHash + text[i]) % mod;
    }

    // Slide window
    for (int i = 0; i <= n - m; i++) {
        if (patHash == txtHash) { 
            // Confirm due to hash collision
            if (text.substr(i, m) == pat)
                positions.push_back(i);
        }

        if (i < n - m) {
            // Rolling hash: remove old char, add new char
            txtHash = (base * (txtHash - text[i] * h) + text[i + m]) % mod;
            if (txtHash < 0) txtHash += mod;
        }
    }

    return positions;
}

/* ===========================
   4. BOYER-MOORE (BAD CHARACTER RULE)
   =========================== */
vector<int> buildBadCharTable(const string &pat) {
    vector<int> bad(256, -1);
    for (int i = 0; i < pat.size(); i++)
        bad[(unsigned char)pat[i]] = i;
    return bad;
}

vector<int> boyerMoore(const string &text, const string &pat) {
    vector<int> positions;
    int n = text.size(), m = pat.size();
    if (m > n) return positions;

    vector<int> bad = buildBadCharTable(pat);
    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == text[shift + j])
            j--; // Match from right

        if (j < 0) {
            positions.push_back(shift); // Full match
            shift += (shift + m < n) ? m - bad[text[shift + m]] : 1;
        } else {
            shift += max(1, j - bad[text[shift + j]]); // Bad character shift
        }
    }

    return positions;
}

/* ===========================
   MAIN - DEMO + DRY RUN
   =========================== */
int main() {
    string text = "ABABDABACDABABCABABABABCABABABABABCDAB";
    string pat  = "ABAB";

    cout << "Text: " << text << "\nPattern: " << pat << "\n\n";

    // Naive
    auto npos = naiveSearch(text, pat);
    cout << "Naive positions: ";
    for (int p : npos) cout << p << " "; cout << "\n";

    // KMP
    auto kpos = KMP(text, pat);
    cout << "KMP positions: ";
    for (int p : kpos) cout << p << " "; cout << "\n";

    // Rabin-Karp
    auto rpos = rabinKarp(text, pat);
    cout << "Rabin-Karp positions: ";
    for (int p : rpos) cout << p << " "; cout << "\n";

    // Boyer-Moore
    auto bpos = boyerMoore(text, pat);
    cout << "Boyer-Moore positions: ";
    for (int p : bpos) cout << p << " "; cout << "\n";

    cout << "\n--- FLOW NOTES ---\n";
    cout << "Naive: Slide pattern one by one and compare all chars\n";
    cout << "KMP: Use LPS to skip rechecking matched prefix\n";
    cout << "Rabin-Karp: Compare hash first, then check substring\n";
    cout << "Boyer-Moore: Compare right-to-left, shift using bad char table\n";

    return 0;
}
