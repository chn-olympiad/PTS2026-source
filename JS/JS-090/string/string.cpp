#include <bits/stdc++.h>

#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define rep_(i,l,r) for(int i=(l);i<(r);i++)
#define per(i,l,r) for(int i=(r);i>=(l);i--)
#define pb(x) push_back(x);
#define sz(s) ((int)s.size())
#define all(s) s.begin(),s.end()

using namespace std;

void inline solve(int C);

signed main(){

    //ios::sync_with_stdio(false);
    //cin.tie(0),cout.tie(0);

    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int C=0,T=1;
    
    cin >> C;
    cin >> T;

    while(T--) solve(C);

    return 0;
}


const int N=53,M=3003,K=103,INF=1061109567;

int n,k,fail[N],dp[N][K][M][2],s1[N],s2[N],nxt[N][2];

int num[N][K][M][2];

string s;

struct Node{
    int a,b,c,d;
    Node(){
        a=b=c=d=0;
    }
    Node(int _a,int _b,int _c,int _d){
        a=_a,b=_b,c=_c,d=_d;
    }
}pre[N][K][M][2];
queue<Node> q;

void inline upd(int& x,int y){
    if(x>y) x=y;
}

void inline solve(int C){
    cin >> n >> k >> s;
    s="@"+s+"#";

    while(!q.empty()) q.pop();
    memset(dp,0x3f,sizeof(dp));
    memset(s1,0,sizeof(s1));
    memset(s2,0,sizeof(s2));
    memset(nxt,0,sizeof(nxt));
    memset(fail,0,sizeof(fail));


    fail[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j && s[j+1]!=s[i]) j=fail[j];
        if(s[j+1]==s[i]) fail[i]=++j;
        //cout << i << " " << fail[i] << endl; 
    }
    rep(i,0,n){
        if(i<=n && s[i+1]=='1') s1[i]=1;
        if(i) s1[i]+=s1[fail[i]];
        s2[i]=s2[fail[i]];
        if(i) s2[i]++;
    }
    rep(i,0,n){
        rep(j,0,1){
            int k=i;
            while(k && s[k+1]-'0'!=j){
                k=fail[k];
            }
            if(s[k+1]-'0'==j){
                nxt[i][j]=k+1;
            }else{
                nxt[i][j]=0;
            }
        }
        //cerr << i << " " << nxt[i][0] << " " << nxt[i][1]  << " " << s1[i] << " " << s2[i]  << " " << fail[i] << endl;
    }

    dp[0][0][0][0]=0;
    q.push(Node(0,0,0,0));
    while(!q.empty()){
        Node tmp=q.front();
        q.pop();
        int dis=dp[tmp.a][tmp.b][tmp.c][tmp.d];
        if(tmp.c==k && tmp.d){
            string ans="";
            while(tmp.a || tmp.b || tmp.c || tmp.d){
                //cout << tmp.a << " " << tmp.c << endl;
                ans.pb(char('0'+num[tmp.a][tmp.b][tmp.c][tmp.d]));
                tmp=pre[tmp.a][tmp.b][tmp.c][tmp.d];
            }
            reverse(all(ans));
            cout << ans << endl;
            return;
        }
        //if(rand()%10000==1) cerr << tmp.a << " " << tmp.b << " " << tmp.c << " " << tmp.d << " " << dis << endl;
        rep(i,0,1){
            Node cur=tmp;
            if(!i) cur.b+=s1[cur.a];
            cur.a=nxt[cur.a][i];
            cur.c+=cur.b+s2[cur.a];
            if(cur.a==n) cur.c--,cur.d=1;
            int &val=dp[cur.a][cur.b][cur.c][cur.d];
            if(cur.c<=k && val>dis+1){
                val=dis+1;
                pre[cur.a][cur.b][cur.c][cur.d]=tmp;
                num[cur.a][cur.b][cur.c][cur.d]=i;
                q.push(cur);
            }
        }
    }
    cout << "Impossible" << endl;
}