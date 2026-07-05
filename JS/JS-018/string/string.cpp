#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=2005;
int lengthhad[N],rhad[N];
int mincost[N],from[N];
signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T; cin >> c >> T;
    for(int te=1;te<=T;++te) {
        int n,k; cin >> n >> k;
        string s; cin >> s;
        if(c>=1 && c<=3) {
            bool ansfound=false;
            string str="";
            for(int l=s.size();l<=15 && !ansfound;++l) {
                for(int i=0;i<(1 << l) && !ansfound;++i) {
                    str="";
                    for(int j=l-1;j>=0;--j)
                        if(i & (1 << j)) str+="1";
                        else str+="0";
                    bool flag=false;
                    for(int j=0;j<l-s.size()+1;++j) {
                        bool flag2=true;
                        for(int k=0;k<s.size();++k)
                            if(str[j+k]!=s[k]) flag2=false;
                        if(flag2) flag=true;
                    }
                    if(!flag) continue;
                    bool bi=false,si=false;
                    int ans=0;
                    for(int i=0;i<l;++i) {
                        bi=false; si=false;
                        for(int j=i;j<l;++j) {
                            if(j-i<s.size()) {
                                if(str[j]>s[j-i] && !si) bi=true;
                                if(str[j]<s[j-i] && !bi) si=true;
                            }
                            if(j-i+1==s.size() && !si) bi=true;
                            if(!bi) ++ans;
                        }
                    }
                    if(ans==k) {
                        cout << str << "\n";
                        ansfound=true;
                    }
                }
            }
            if(!ansfound) cout << "Impossible\n";
        }
        else if(c>=4 && c<=6) {
            if(s.size()==1) {
                cout << "Impossible\n";
                continue;
            }
            memset(mincost,0x7f,sizeof(mincost));
            memset(from,0,sizeof(from));
            memset(rhad,0,sizeof(rhad));
            for(int i=1;i<N;++i) {
                lengthhad[i]=lengthhad[i-1]+min(i,(int)(s.size()-1));
                if(lengthhad[i]<=k) rhad[lengthhad[i]]=i;
            }
            for(int i=s.size();i<N;++i)
                if(lengthhad[i]<=k) mincost[lengthhad[i]]=i;
            for(int i=N-1;i>=1;--i)
                if(lengthhad[i]<=k)
                    for(int j=0;j<N;++j)
                        if(j+lengthhad[i]<=k)
                            if(mincost[j+lengthhad[i]]>mincost[j]+i+1) {
                                mincost[j+lengthhad[i]]=mincost[j]+i+1;
                                from[j+lengthhad[i]]=j;
                            }
            if(mincost[k]>=INT_MAX) cout << "Impossible\n";
            else {
                stack <int> stk;
                int tmp=k;
                while(tmp) {
                    stk.push(rhad[tmp-from[tmp]]);
                    tmp=from[tmp];
                }
                for(int i=1;i<=stk.top();++i) cout << 0;
                stk.pop();
                while(!stk.empty()) {
                    cout << 1;
                    for(int i=1;i<=stk.top();++i) cout << 0;
                    stk.pop();
                }
                cout << "\n";
            }
        }
    }
    return 0;
}