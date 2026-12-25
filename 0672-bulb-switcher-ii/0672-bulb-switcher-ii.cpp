
class Solution {
public:
    int flipLights(int n, int presses) {

        n = min(n, 6);

        queue<string> q;
        q.push(string(n, '1'));

        for(int p = 0; p < presses; p++) {

            int sz = q.size();
            set<string> st;

            while(sz--) {

                string s = q.front();
                q.pop();

                for(int b = 0; b < 4; b++) {

                    string t = s;

                    for(int i = 0; i < n; i++) {

                        int bulb = i + 1;

                        bool flip = false;

                        if(b == 0)
                            flip = true;

                        else if(b == 1 && bulb % 2 == 0)
                            flip = true;

                        else if(b == 2 && bulb % 2 == 1)
                            flip = true;

                        else if(b == 3 && bulb % 3 == 1)
                            flip = true;

                        if(flip)
                            t[i] = (t[i] == '1' ? '0' : '1');
                    }

                    st.insert(t);
                }
            }

            for(auto &x : st)
                q.push(x);
        }

        set<string> ans;

        while(!q.empty()) {
            ans.insert(q.front());
            q.pop();
        }

        return ans.size();
    }
};
