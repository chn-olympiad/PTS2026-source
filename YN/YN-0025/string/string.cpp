#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstring>
#include<queue>
#include<unordered_map>

using namespace std;
typedef long long ll;

int c,t;

struct node {
    string s;
    bool operator < (const auto&other) const {
        return s > other.s;
    }
};

bool comp (string s1,string s2) { //s1<s2
    return s1<s2;
}

void solve() {
    int n,k; string s;
    cin>>n>>k>>s;
    int origin=n*(n+1)/2-1;
    if (k==origin) {
        cout<<s<<endl;
    }
    else if (k<origin) {
        cout<<"Impossible"<<endl;
    }
    else {
        if (s=="0" && k==0) {
            cout<<0<<endl;
            return;
        }
        if (s=="0" && k!=0) {
            cout<<"Impossible"<<endl;
            return ;
        }

        if (c>=4 && c<=6) { //spe B
            int rem=k-origin;
            if (rem%(n-1)==0) {
                for (int i=1;i<=rem/(n-1)+n;i++) {
                    cout<<0;
                }
                cout<<endl;
            } else {
                bool suc=false;
                priority_queue<node> q;
                q.push({s});
                while (!q.empty()) {
                    if (suc) break;
                    string ns=q.top().s;
                    q.pop();
                    int nslen=ns.length();
                    int cnt=0;

                    for (int ilen=1;ilen<=nslen;ilen++) {
                        if (cnt>k) break;
                        for (int left=0;left<nslen;left++) {
                            if (cnt>k) break;
                            if (left+ilen-1<nslen) {
                                if (comp(ns.substr(left,ilen),s)) {
                                    cnt++;
                                }
                            }
                        }
                    }
                    if (cnt>k) {
                        continue;
                    }
                    else if (cnt==k) {
                        cout<<ns<<endl;
                        suc=true;
                    }
                    else {
                        q.push({ns+"0"});
                        q.push({ns+"1"});
                        q.push({"0"+ns});
                        q.push({"1"+ns});
                    }
                }
                if (!suc) cout<<"Impossible"<<endl;
            }
        }
        else {
            bool suc=false;
            priority_queue<node> q;
            q.push({s});
            while (!q.empty()) {
                if (suc) break;
                string ns=q.top().s;
                q.pop();
                int nslen=ns.length();
                int cnt=0;

                for (int ilen=1;ilen<=nslen;ilen++) {
                    if (cnt>k) break;
                    for (int left=0;left<nslen;left++) {
                        if (cnt>k) break;
                        if (left+ilen-1<nslen) {
                            if (comp(ns.substr(left,ilen),s)) {
                                cnt++;
                            }
                        }
                    }
                }
                if (cnt>k) {
                    continue;
                }
                else if (cnt==k) {
                    cout<<ns<<endl;
                    suc=true;
                }
                else {
                    q.push({ns+"0"});
                    q.push({ns+"1"});
                    q.push({"0"+ns});
                    q.push({"1"+ns});
                }
            }
            if (!suc) cout<<"Impossible"<<endl;
        }

    }
}

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cin>>c>>t;
    while (t--) solve();
    return 0;
}


//---L_babe_B