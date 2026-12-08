class Solution {
public:
    string minWindow(string s, string t) {
        if(t.empty()) return "";
        //smallest window in s that contains all characters of t (with the right counts)
        int l = 0;
        int n = s.length();
        int m = t.length();
        
        unordered_map<char, int> countT, window; //window is an empty map for curr window counts
        for(char c: t){ 
            countT[c]++;
        }

        int have = 0; // how many char curr meet the required count
        int need = countT.size(); //how many more char are req
        pair<int, int> res = {-1,-1}; 
        int reslen = INT_MAX;
        
        for(int r= 0; r<n; r++){
            char c = s[r];
            window[c]++;

            if(countT.count(c) && window[c] == countT[c]) have++;

            while(have == need){ //window is valid, so store in res
                if((r-l+1) < reslen){
                    reslen = r-l+1;
                    res = {l,r};
                }
        //shrink from left
                window[s[l]]--;
                if(countT.count(s[l]) && window[s[l]] < countT[s[l]]) {
                    have--;
                }
                l++;
            }
        }
        return reslen == INT_MAX ? "" : s.substr(res.first, reslen);
        //TC O(n+m) & SC O(k) k->total no of unique char
    }
};
