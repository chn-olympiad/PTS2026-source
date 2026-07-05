#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,ll;
string s;
char st[10005];
bool flag=1;
bool chk(int l,int r,string st){
    for(int i=l;i<=r;i++){
        //cout<<l<<" "<<r<<" "<<st[i]<<" "<<s[i-l]<<endl;
        if(st[i]<s[i-l])return 1;
        if(st[i]>s[i-l])return 0;
    }
    if(ll>r-l+1)return 1;
    return 0;
}
bool chk2(int start,string st){
    for(int i=start;i<=start+ll-1;i++){
        if(st[i]!=s[i-start])return 0;
    }
    return 1;
}
bool check(int len,string st){
    int ans=0;
    bool flg=0;
    for(int i=1;i+ll-1<=len;i++){
        if(chk2(i,st))flg=1;
    }
    if(!flg)return 0;
    //for(int i=1;i<=len;i++)cout<<st[i];
    //cout<<endl;
    for(int i=1;i<=len;i++){
        for(int j=1;j<=i;j++){
            if(chk(j,i,st)){
                //cout<<j<<" "<<i<<endl;
                ans++;
            }
        }
    }
    //for(int i=1;i<=len;i++)cout<<st[i];
    //cout<<endl;
    //cout<<ans<<endl;
    //cout<<st<<" "<<ans<<endl;
    return ans==k;
}
void bfs(){
    queue<pair<int,string> >q;
    q.push({1," 0"});
    q.push({1," 1"});
    while(!q.empty()){
        int sum=q.front().first;
        string st=q.front().second;
        q.pop();
        if(sum>15)continue;
        if(check(sum,st)){
            for(int i=1;i<=sum;i++)cout<<st[i];
            cout<<'\n';
            flag=0;
            return;
        }
        q.push({sum+1,st+'0'});
        q.push({sum+1,st+'1'});
    }
}
/*
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
Impossible
000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
Impossible
Impossible
*/
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        ll=s.size();
        if(c<=3){
            flag=1;
            bfs();
            if(flag){
                cout<<"Impossible\n";
            }
        }
        else{
            long long l=ll+1,r=1e5,ans=0;
            while(l<=r){
                int mid=(l+r)>>1;
                if((mid-ll+1)*(mid+ll)/2>=k){
                    if((mid-ll+1)*(mid+ll)/2==k)ans=mid;
                    r=mid-1;
                }
                else l=mid+1;
            }
            if(ans==0)cout<<"Impossible\n";
            else{
                for(int i=1;i<=ans;i++)cout<<'0';
                cout<<'\n';
            }
        }
    }
    return 0;
}
