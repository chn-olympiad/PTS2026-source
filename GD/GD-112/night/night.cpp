#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+7;
const int mod=0;
int a[N],b[N];
int c,T;
int n,m;
deque<int>cur;
bool check(){
    int i=1;
    for(auto x:cur){
        if(x!=b[i]) return false;
        i++;
    }
    return true;
}
vector<int>res;
vector<int>op;
bool flag;
void dfs(){
    if(flag) return;
//	for(auto x:cur) cout<<x<<" ";
//	cout<<"\n";
    if(cur.size()==m){
        if(check()) flag=true,res=op;
        return;
    }
    int x=cur.front();cur.pop_front();
    int y=cur.front();cur.pop_front();
    cur.push_back(x^y);
    op.push_back(1);
    dfs();
    op.pop_back();
    cur.pop_back();
    cur.push_front(y);
    cur.push_front(x);
    
    x=cur.back();cur.pop_back();
    y=cur.back();cur.pop_back();
    cur.push_front(x^y);
    op.push_back(2);
    dfs();
    op.pop_back();
    cur.pop_front();
    cur.push_back(y);
    cur.push_back(x);
    return;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(m==1){
        	int vv=0;
        	for(int i=1;i<=n;i++) vv=(vv^a[i]);
        	if(vv==b[1]){
        		cout<<"Yes\n";
        		for(int i=1;i<n;i++) cout<<"1 ";
        		cout<<"\n";
			}else cout<<"No\n";
			continue;
		}
        cur.clear();
        for(int i=1;i<=n;i++) cur.push_back(a[i]);
        flag=false;
        dfs();
        if(flag){
            cout<<"Yes\n";
            for(auto x:res) cout<<x<<" ";
            cout<<"\n";
        }else cout<<"No\n";
    }
    return 0;
}