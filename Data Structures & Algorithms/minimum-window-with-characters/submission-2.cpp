class Solution {
public:
    string minWindow(string s, string t) {
        if(t.size() > s.size()) {
            return "";
        }

        // convert t into an unordered map
        unordered_map<char, int> freqs;
        unordered_map<char, int> window;

        for(int i = 0; i < t.size(); ++i) {
            freqs[t[i]]++;
            window[s[i]]++;
        }

        

        int l = 0;
        int r = t.size() - 1;
        string min_window = "";


        while(l <= s.size() - t.size()) {
            // if no substring found, move right pointer forward
            // if substring found, move left pointer forward
            bool contained = is_contained(window, freqs);

            while (!contained && r < s.size()) {
                r++;
                window[s[r]]++;
                contained = is_contained(window, freqs);
            }  

            if(contained && (r - l + 1 < min_window.size() || min_window == "")) {
                min_window = s.substr(l, r - l + 1);
            }

            window[s[l]]--;
            l++;
            
        }


        return min_window;
    }

    bool is_contained(unordered_map<char, int>& s_map, unordered_map<char, int>& t_map) {
        for(const auto& it : t_map) {
            auto s_it = s_map.find(it.first);

            if(s_it == s_map.end() || s_it -> second < it.second) {
                return false;
            }
        }

        return true;
    }
};
