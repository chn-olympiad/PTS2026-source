#include "starmap.h"
int id;
std::vector<int>e[N];
void init(int c, int t) {
    id = c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    int cnt[4] = {0,0,0,0};
    vector<vector<int> >tmp[4];
    map<pair<int,int>,int>mp;
    for(int i = 0; i<m; i++) mp[make_pair(u[i],v[i])] = mp[make_pair(v[i],u[i])] = 1;
    if(id>=5 && id<=7){
        for(int i = 1; i<=n; i++){
            for(int j = i+1; j<=n; j++){
                for(int k = j+1; k<=n; k++){
                    int tmp = 0;
                    if(mp[make_pair(i,j)]==1) tmp++;
                    if(mp[make_pair(j,k)]==1) tmp++;
                    if(mp[make_pair(i,k)]==1) tmp++;
                    vector<int>t;
                    t.push_back(i), t.push_back(j), t.push_back(k);

                }
            }
        }
    }
}
