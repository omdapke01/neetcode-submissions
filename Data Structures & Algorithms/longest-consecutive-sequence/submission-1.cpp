class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        //hashmap TC O(N) and SC O(1)
        unordered_map<int, int> mp;
        int res = 0;

        for(int num : nums){
            if(!mp[num]){
                mp[num] = mp[num-1] + mp[num+1] +1;
                mp[num - mp[num - 1]] = mp[num];
                mp[num + mp[num + 1]] = mp[num];
                res = max(res, mp[num]);
            }
        }
        return res;
        // tc and sc O(N)
        // unordered_set<int> numSet(nums.begin(), nums.end());
        // int longest = 0;

        // for(int num : numSet){
        //     if(numSet.find(num-1) == numSet.end()){
        //         int len = 1;
        //         while(numSet.find(num + len) != numSet.end()) len++;

        //         longest = max(longest, len);
        //     }
        // }
        // return longest;
    }      
};
