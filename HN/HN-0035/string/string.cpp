#include<bits/stdc++.h>
using namespace std;
const int kmaxn=205,kmaxk=3005,B=88,Ma=1e8;
int idT,T,n,k,dp[kmaxn][kmaxk][B][2];
int fr[kmaxn][kmaxk][B][2];
int gt(int x,int y,int z,int w){
    return x*kmaxk*B*2+y*B*2+z*2+w;
}
pair<pair<int,int>,pair<int,int> >Pt(int x){
    return {{x/kmaxk/B/2,x/B/2%kmaxk},{x/2%B,x%2}};
}
string S,SS;
int ba[kmaxn],to[kmaxn][2];//KMP，如果本来在i，加入0/1后会到哪个位置。
//可能需要一个数组专门记录转移前缀。
int ft[kmaxn][2][2];//第一维表示这一步转移增加了多少个d，第二维表示这一步转移对答案加成是多少
//可以暴力做这一步。
bool Check(string A,string B){//A是否严格小于B
    for(int i=0;i<min(A.size(),B.size());i++){
        if(A[i]!=B[i])return A[i]<B[i];
    }
    return A.size()<B.size();
}
void Solve(){
    cin>>n>>k;
    cin>>S;SS=S;
    S='0'+S;
    ba[1]=0;
    for(int i=2;i<=n;i++){
        int nw=ba[i-1];
        while(nw&&S[nw+1]!=S[i])nw=ba[nw];
        if(S[nw+1]==S[i])ba[i]=nw+1;
        else ba[i]=0;
    }
    for(int i=0;i<=n;i++){
        if(i!=n){
            to[i][S[i+1]-'0']=i+1;
            char st=(S[i+1]=='1'?'0':'1');
            int tt=i;
            while(tt&&S[tt+1]!=st){
                tt=ba[tt];
            }
            if(S[tt+1]==st){
                to[i][(S[i+1]-'0')^1]=tt+1;
            }else{
                to[i][(S[i+1]-'0')^1]=0;//从头开始了
            }
        }else{
            int tt=ba[i];
            to[i][0]=to[tt][0];
            to[i][1]=to[tt][1];
        }
    }
    //为了O(1)转移，需要预处理这个每一步对答案的贡献
    for(int i=0;i<=n;i++){
        //先计算加成
        //选择0
        ft[i][0][1]=ft[i][1][1]=0;
        for(int j=1;j<=i+1;j++){//枚举开头
            string O="";
            for(int r=j;r<=i;r++){
                O+=S[r];
            }
            O+='0';
            ft[i][0][1]+=Check(O,SS);
        }
        for(int j=1;j<=i+1;j++){//枚举开头
            string O="";
            for(int r=j;r<=i;r++){
                O+=S[r];
            }
            O+='1';
            ft[i][1][1]+=Check(O,SS);
        }
        //计算对d的贡献
        ft[i][0][0]=ft[i][1][0]=0;
        for(int j=1;j<=i-to[i][0]+1;j++){//被删掉的前缀
            string O="";
            for(int r=j;r<=i;r++){
                O+=S[r];
            }
            O+='0';
            ft[i][0][0]+=Check(O,SS);
        }
        for(int j=1;j<=i-to[i][1]+1;j++){
            string O="";
            for(int r=j;r<=i;r++){
                O+=S[r];
            }
            O+='1';
            ft[i][1][0]+=Check(O,SS);
        }
    }
    //初始化
    for(int i=0;i<kmaxn;i++){
        for(int j=0;j<kmaxk;j++){
            for(int d=0;d<B;d++){
                dp[i][j][d][0]=dp[i][j][d][1]=Ma;
            }
        }
    }
    dp[0][0][0][0]=0;
    int aa=0,bb=0,cc=0,dd=0;
    int Mk=kmaxk-1,Mb=B-1;
    for(int d=0;d<=k;d++){
        for(int i=n;i>=0;i--){
            int R=gt(i,d,0,0);
            for(int c=0;c<B&&c*(c-1)/2<=d;c++,R+=2){
                for(int e=0;e<2;e++){
                    aa=to[i][0],bb=min(Mk,d+ft[i][0][1]+c),cc=min(Mb,c+ft[i][0][0]),dd=(to[i][0]==n)|e;
                    if(dp[aa][bb][cc][dd]>dp[i][d][c][e]+1){
                        dp[aa][bb][cc][dd]=dp[i][d][c][e]+1;
                        fr[aa][bb][cc][dd]=R+e;
                    }
                    aa=to[i][1],bb=min(Mk,d+ft[i][1][1]+c),cc=min(Mb,c+ft[i][1][0]),dd=(to[i][1]==n)|e;
                    if(dp[aa][bb][cc][dd]>dp[i][d][c][e]+1){
                        dp[aa][bb][cc][dd]=dp[i][d][c][e]+1;
                        fr[aa][bb][cc][dd]=R+e;
                    }
                }
            }
        }
        if(n==1){
            for(int i=n;i>=0;i--){
                int R=gt(i,d,0,0);
                for(int c=0;c<B&&c*(c-1)/2<=d;c++,R+=2){
                    for(int e=0;e<2;e++){
                        aa=to[i][0],bb=min(Mk,d+ft[i][0][1]+c),cc=min(Mb,c+ft[i][0][0]),dd=(to[i][0]==n)|e;
                        if(dp[aa][bb][cc][dd]>dp[i][d][c][e]+1){
                            dp[aa][bb][cc][dd]=dp[i][d][c][e]+1;
                            fr[aa][bb][cc][dd]=R+e;
                        }
                        aa=to[i][1],bb=min(Mk,d+ft[i][1][1]+c),cc=min(Mb,c+ft[i][1][0]),dd=(to[i][1]==n)|e;
                        if(dp[aa][bb][cc][dd]>dp[i][d][c][e]+1){
                            dp[aa][bb][cc][dd]=dp[i][d][c][e]+1;
                            fr[aa][bb][cc][dd]=R+e;
                        }
                    }
                }
            }
        }
    }
    int mi=Ma;pair<int,int>G;
    for(int i=0;i<=n;i++){
        for(int c=0;c<B;c++){
            mi=min(mi,dp[i][k][c][1]);
            if(mi==dp[i][k][c][1]){
                G={i,c};
            }
        }
    }
    if(mi==Ma){
        cout<<"Impossible\n";
        return ;
    }
    aa=G.first,bb=k,cc=G.second,dd=1;
    string At="";
    while(aa||bb||cc||dd){
        pair<pair<int,int>,pair<int,int> >D=Pt(fr[aa][bb][cc][dd]);
        if(to[D.first.first][0]==aa)At+='0';
        else At+='1';
        aa=D.first.first,bb=D.first.second,cc=D.second.first,dd=D.second.second;
    }
    reverse(At.begin(),At.end());
    cout<<At<<"\n";
    return ;
}
//O(1)转移，需要预处理
//需要知道前缀有多少位置第一个和s不同的地方小于s，每次往后添加一个0或1都会使答案+=x
//设：dp[i][j][k]表示：当前最长和s前缀匹配的后缀长为i，答案已经为j，前面有k个位置，满足字典序严格小于s。
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>idT>>T;
    while(T--){
        Solve();
    }
    return 0;
}