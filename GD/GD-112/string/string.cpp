#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+7;
const int mod=0;
vector<int>eq;
bool a[N];
string s;
int c,T;
int n,k;
vector<int>res;
deque<int>cur;
int res_len;
bool flag;
void dfs(int cnt,int h,int len){
//	cout<<len<<"\n";
//	if(len>10) return;
//	cout<<cnt<<" "<<h<<"\n";
//	for(auto x:cur) cout<<x;
//	cout<<"\n";
    if(cnt>k) return;
    if(len>=res_len) return;
    if(cnt==k){
    	flag=true;
        res_len=len;res.clear();
        for(auto x:cur) res.push_back(x);
        return;
    }
    //head 0
    cur.push_front(0);
    int i=0,d=0,lh=0;
    for(auto x:cur){
        i++;
        if(i>n) break;
        if(a[i]==x&&i!=n) d++;
        else{
        	if(x<a[i]) lh=1,d=cur.size();
        	break;
        }
    }
    dfs(cnt+d,h+lh,len+1);
    cur.pop_front();

    //tail 0
    i=0,d=0,lh=0;
    vector<int>tmp;
    tmp=eq;
	eq.clear();
    for(auto p:tmp){
        if(a[p+1]==0){
            d++;
            if(p<n-2) eq.push_back(p+1);
        }else lh++,d++;
    }
    if(a[1]==0){
        d++;
        eq.push_back(1);
    }else lh++,d++;
    cur.push_back(0);
    dfs(cnt+d+h,h+lh,len+1);
    cur.pop_back();

    //tail 1
    i=0,d=0,lh=0;
    eq.clear();
    for(auto p:tmp){
        if(a[p+1]==1){
            d++;
            if(p<n-2) eq.push_back(p+1);
        }
    }
    if(a[1]==1){
        d++;
        eq.push_back(1);
    }
    cur.push_back(1);
    dfs(cnt+d+h,h+lh,len+1);
    cur.pop_back();
    eq=tmp;

    //head 1
    cur.push_front(1);
    i=0,d=0,lh=0;
    for(auto x:cur){
        i++;
        if(i>n) break;
        if(a[i]==x&&i!=n) d++;
        else{
			if(x<a[i]) lh=1,d=cur.size();
        	break;
    	}
    }
    dfs(cnt+d,h+lh,len+1);
    cur.pop_front();
    return;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>s;
        res.clear(),res_len=k;
        eq.clear();cur.clear();
        bool c=false;
        for(int i=0;i<n;i++) a[i+1]=(s[i]=='1'),c=(c|a[i+1]);
        if(c==false){
            if(n==1){
                cout<<"Impossible\n";
                continue;
            }
        }
        int cnt=0,h=0;
        for(int i=1;i<=n;i++){
            cur.push_back(a[i]);
            int d=0;
            for(int j=1;i+j-1<=n;j++){
                if(a[i+j-1]==a[j]){
                    d++;
                    if(i+j-1<n-1) eq.push_back(n-i+1);
                    continue;
                }
                if(a[i+j-1]<a[j]) d=n-i+1,h++;
                break;
            }
            cnt=cnt+d;
        }cnt--;
//        cout<<cnt<<" "<<h<<"\n";
		res_len=1e4;flag=false;
        if(n<=15) res_len=15;
		dfs(cnt,h,n);
		if(flag==false){
            cout<<"Impossible\n";
            continue;
		}
        for(auto x:res) cout<<x;
        cout<<"\n";
    }
    return 0;
}
/*
0 5
1 1 
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/