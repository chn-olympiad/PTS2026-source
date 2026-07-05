#include <bits/stdc++.h>
using namespace std;
//#define M0ka :)
#define int long long
#define fr(i,s,e) for(int i=s;i<=e;i++)
#define dfr(i,s,e) for(int i=s;i>=e;i--)
string s;
int n,k;
int mp[20];
bool ck(int len){
    int ct=0;
    bool vs=0;
    fr(i,1,len){
        bool f=1;
        fr(j,i,len){
            int now=j-i;
            if(f&&now<s.size()&&mp[j]>s[now]-'0')break;
            if(now<s.size())f&=mp[j]==s[now]-'0';
            if(now==s.size()-1&&f)vs=1;
            if(f&&now==s.size()-1)break;
            ct++;
        }
    }
   // cout << ct << endl;
    return ct==k&&vs;
}
void solve1(){
    fr(len,s.size(),15){
        fr(v,0,(1<<len)-1){
            fr(i,1,len)mp[i]=(v>>(i-1))&1;
            if(ck(len)){
                fr(i,1,len){
                    cout << mp[i] ;
                }
                cout << endl;
                return;
            }
        }
    }
    cout << "Impossible" << endl;
}
int dp1[4010][52];
pair<pair<int,int>,int>op1[4010][52];
void solve2(){
    memset(dp1,0x3f,sizeof dp1);
    dp1[0][n]=0;
    fr(i,0,k){
        dfr(j,n,0){
            // co0
            if(dp1[i+min(n-1,j+1)][min(n,j+1)]>dp1[i][j]+1){
                dp1[i+min(n-1,j+1)][min(n,j+1)]=dp1[i][j]+1;
                op1[i+min(n-1,j+1)][min(n,j+1)]={{i,j},0};
            }
            //co1
            if(dp1[i][0]>dp1[i][j]+1){
                dp1[i][0]=dp1[i][j]+1;
                op1[i][0]={{i,j},1};
            }
        }
    }

    int ct=n*(n+1)/2-1;
    if(ct>k){
         cout << "Impossible" << endl;
         return;
    }
    if(ct==k){
            cout << s << endl;
    return;
    }
    /*fr(i,0,k){
    int minv=0x3f3f3f3f;
    fr(j,0,n)minv=min(minv,dp1[i][j]);
    cout << i << " " <<  minv <<  endl;
    }
    cout << endl;*/
    int nd=k-ct,mina=0x3f3f3f3f,minp=-1;
    fr(i,0,nd){
        int nv1=0x3f3f3f3f,nv2=0x3f3f3f3f;
        fr(j,0,n)nv1=min(nv1,dp1[i][j]),nv2=min(nv2,dp1[nd-i][j]);
        if(nv1+nv2<mina){
            mina=nv1+nv2;
            minp=i;
        }
    }
  //  cout << nd << " " << minp <<  " " << mina << endl;
    string sl="",sr="";
    int nv1=0x3f3f3f3f,nv2=0x3f3f3f3f;
    fr(j,0,n)nv1=min(nv1,dp1[minp][j]),nv2=min(nv2,dp1[nd-minp][j]);
     fr(j,0,n)if(dp1[minp][j]==nv1){
      //   cout << minp << " " << j<< endl;
        int pi=minp,pj=j;
        while(pi!=0||pj!=0){
            sl+=(char)(op1[pi][pj].second+'0');
            pair<int,int> t=op1[pi][pj].first;
            pi=t.first,pj=t.second;
        }
        break;
     }
    fr(j,0,n)if(dp1[nd-minp][j]==nv2){
        // cout << nd-minp << " " << j<< endl;
        int pi=nd-minp,pj=j;
        while(pi!=0||pj!=0){
            sr+=(char)(op1[pi][pj].second+'0');
            pair<int,int> t=op1[pi][pj].first;
            pi=t.first,pj=t.second;
        }break;
     }
     reverse(sr.begin(),sr.end());
     cout << sl+s+sr << endl;
}
void solve3(){

}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
  //  s="1";k=1;
  //  mp[1]=1;
  //  cout << ck(2) << endl;
   // return 0;
    int c,T;
    cin >> c >> T;
    while(T--){
        cin >> n >> k;
        cin >> s;
        if(1<=c&&c<=3)solve1();
        else if(4<=c&&c<=6)solve2();
        else if(7<=c&&c<=9)solve3();
    }
    return 0;
}
