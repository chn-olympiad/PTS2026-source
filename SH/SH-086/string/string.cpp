 #include<iostream>
 using namespace std;
 const int N=52,K=2002;
 int c,t,n,k,pre1[K][2][K],pre2[K][2][K],pre3[K][2][K],ans[K];
 bool dp[K][2][K];
 char s[N],u[N];
 int cmp(int l,int r){
    int i;
    for(i=0;i<n&&i+l<=r;i++)
        if(s[i]!=u[i+l])return u[i+l]<s[i]?1:-1;
    return i<n?1:i+l<=r?-1:0;
 }
 bool check(){
    bool incl=false;
    int cnt=0;
    for(int l=0;u[l];l++)
        for(int r=l;u[r];r++)
            if(!incl&&r-l+1==n&&cmp(l,r)==0)incl=true;
            else if(cmp(l,r)==1&&++cnt>k)return false;
    return incl&&cnt==k;
 }
 void solve_a(){
    for(int len=1;len<=15;len++)
        for(int i=0;i<1<<len;i++){
            for(int j=0;j<len;j++)u[j]=(i>>j)&1?'1':'0';
            u[len]='\0';
            if(check()){
                cout<<u<<"\n";
                return;
            }
        }
    cout<<"Impossible\n";
 }
 void solve_b(){
    for(int i=1;i<K;i++){
        for(int j=0;j<2;j++)
            for(int l=0;l<=k;l++){
                dp[i][j][l]=0;
                for(int m=0;m<i;m++){
                    int x=i-m<=n?(i-m)*(i-m+1)>>1:((i-m<<1)-n+1)*n>>1;
                    if(x>l)continue;
                    if(j){
                        if(m&&dp[m-1][1][l-x]){
                            dp[i][j][l]=true;
                            pre1[i][j][l]=m-1,pre2[i][j][l]=1,pre3[i][j][l]=l-x;
                            break;
                        }if((m?dp[m-1][0][l-x]:l==x)&&i-m>=n){
                            dp[i][j][l]=true;
                            pre1[i][j][l]=m-1,pre2[i][j][l]=1,pre3[i][j][l]=l-x;
                            break;
                        }
                    }else{
                        if((m?dp[m-1][0][l-x]:l==x)&&i-m<n){
                            dp[i][j][l]=true;
                            pre1[i][j][l]=m-1,pre2[i][j][l]=1,pre3[i][j][l]=l-x;
                            break;
                        }
                    }
                }
            }
        if(dp[i][1][k]){
            int i1=i,j1=1,l1=k,t=0;
            while(i1>0)
                ans[t++]=i1,
                i1=pre1[i1][j1][l1],j1=pre2[i1][j1][l1],l1=pre2[i1][j1][l1];
            for(int x=1,y=t-1;x<=i;x++)
                if(x!=ans[y]+1)cout<<0;
                else cout<<1,y--;
            cout<<"\n";
            return;
        }
    }
    cout<<"Impossible\n";
 }
 int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    cin>>c>>t;
    for(int ti=0;ti<t;ti++){
        cin>>n>>k>>s;
        if(1<=c&&c<=3)solve_a();
        else if(4<=c&&c<=6)solve_b();
    }
    return 0;
 }
