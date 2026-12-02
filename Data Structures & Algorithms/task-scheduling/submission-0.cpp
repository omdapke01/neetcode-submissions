class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        unordered_map<char, int> mp;
        for(char c : tasks){
            mp[c]++;
        }
        priority_queue<int> pq;
        for(auto &it : mp){
            pq.push(it.second);
        }

        queue<pair<int, int>> q; //{rem freq, avl time}
        int currTime = 0;

        while(!pq.empty() || !q.empty()){
            currTime++;

            if(!pq.empty()){
                int freq = pq.top();
                pq.pop();
                freq--;

                if(freq> 0) {
                    q.push({freq, currTime + n});
                }
            } else if(!q.empty()){
                currTime = max(currTime, q.front().second);
            }

            if(!q.empty() && q.front().second == currTime){
                pq.push(q.front().first);
                q.pop();
            }
        }
        return currTime;
    }
};
