class Solution {
public:
    void dfs(int idx, vector<vector<int>> &adj,vector<int> &comp,int num,vector<vector<int>> &grps){
        comp[idx] = num ;
        grps[num].push_back(idx) ;
        for(auto &x:adj[idx]){
            if(comp[x]==-1){
                dfs(x,adj,comp,num,grps) ;
            }
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length() ;
        vector<vector<int>> grps(n) ;
        vector<vector<int>> adj(n) ;
        for(auto &i:pairs){
            int x = i[0],y=i[1] ;
            adj[x].push_back(y) ;
            adj[y].push_back(x) ;
        }
        int c = 0 ;
        vector<int> comp(n,-1) ;
        for(int i = 0 ; i<n ; ++i){
            if(comp[i]!=-1)continue ;
            dfs(i,adj,comp,c++,grps) ;
        }

        for(int i = 0 ;i<c ; ++i){
            sort(grps[i].begin(),grps[i].end(),[&](int a,int b){
                return s[a]>s[b] ;
            }) ;
        }
        string ans;
        for(int i = 0 ; i<n ; ++i){
            int grp = comp[i] ;
            ans.push_back(s[grps[grp].back()]) ;
            grps[grp].pop_back() ;
        }
        return ans ;
    }
};
