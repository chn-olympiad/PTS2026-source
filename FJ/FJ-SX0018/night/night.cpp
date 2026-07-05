#include<bits/stdc++.h>

using namespace std;

const int N = 253;

int Tid;
int n, m;
int a[N], b[N];
vector<int> aa, bb;
int cnt;
int cz[N];

bool dfs(vector<int> &st){
    if(st.size() == m){
        if(st == bb){
            puts("Yes");
            for(int i = 1; i <= cnt; i++){
                printf("%d ", cz[i]);
            }
            puts("");
            return 1;
        }
        return 0;
    }

    vector<int> tt;

    int x = st[0] ^ st[1];
    for(int i = 2; i < st.size(); i++){
        tt.push_back(st[i]);
    }
    tt.push_back(x);
    cz[++cnt] = 1;
    if(dfs(tt)) return 1;

    if(m != 1){
        tt.clear();
        x = st[st.size()-1] ^ st[st.size()-2];
        tt.push_back(x);
        for(int i = 0; i+2 < st.size(); i++){
            tt.push_back(st[i]);
        }
        cz[cnt] = 2;
        if(dfs(tt)) return 1;
    }

    cnt--;
    return 0;
}

void W(){
    cnt = 0;
    scanf("%d%d", &n, &m);
    aa.resize(n);
    bb.resize(m);
    for(int i = 1; i <= n; i++){
        scanf("%d", &a[i]);
        aa[i-1] = a[i];
    }
    for(int i = 1; i <= m; i++){
        scanf("%d", &b[i]);
        bb[i-1] = b[i];
    }
    if(!dfs(aa)){
        puts("No");
    }
}

int main(){

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    
    scanf("%d", &Tid);
    int T = 0;
    scanf("%d", &T);
    while(T--) W();

    return 0;
}