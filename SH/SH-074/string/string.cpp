#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t;
ll n,k;
string s;
bool check(string str){
    ll cnt = 0;
    bool flag = 0;
    for(ll i = 0;i+n<=str.size();i++){
        bool flag2=1;
        for(ll j = i;j<i+n;j++){
            if(str[j]!=s[j-i]){
                flag2 = 0; break;
            }
        }
        if(flag2){
            flag = 1; break;
        }
    }
    if(flag == 0){
        //cout<<"wrong 0\n";
        return 0;

    }
    //cout<<"str = "<<str<<"\n";
    for(ll i = 0;i<str.size();i++){
        for(ll j = 1;i+j<=str.size();j++){
            if(str.substr(i,j)<s){
                //cout<<"(i,j)=("<<i<<", "<<j<<")\n";
                cnt++;
            }
        }
    }
    if(cnt==k){
        return 1;
    }
    //cout<<"wrong: cnt = "<<cnt<<"\n";
    return 0;
}
string bf(ll len){
    string str;
    for(ll i = 0;i<(1<<len);i++){
        //cout<<"i = "<<i<<"\n";
        str = "";
        for(ll j = 0;j<len;j++){
            if(i&(1<<j)){
                str += "1";
            }else{
                str += "0";
            }
        }   
        //cout<<"str:"<<str<<"\n";
        if(check(str)){
            return str;
        }
        
    }
    return "fail";
}
void solve123(){
    for(ll i = n;i<=15;i++){
        //cout<<"I = "<<i<<"\n";
        string res = bf(i);
        if(res!="fail"){
            cout<<res<<"\n";
            //cout<<"-------------\n";
            return;
        }
    }
    cout<<"Impossible"<<"\n";
    //cout<<"-------------\n";
    return;
}
ll dp[5009];
ll lst_character_num[5009];
ll lst_k[5009];
void solve456(){
    if(n*(n-1)/2-1+n>k){
        cout<<"Impossible"<<"\n";
        return;
    }else if(n*(n-1)/2-1+n==k){
        cout<<s<<"\n";
        return;
    }else{
        memset(dp, 0x3f, sizeof(dp));
        memset(lst_character_num, 0, sizeof(lst_character_num));
        memset(lst_k,0,sizeof(lst_k));
        dp[0] = 0;
        for(ll i = 1;i<=k-(n*(n-1)/2-1+n);i++){
            for(ll j = 1;j<=n;j++){
                ll k_contribution = j*(j+1)/2;
                if(j==n) k_contribution--;
                if(i-k_contribution>=0){
                    if(dp[i] > dp[i-k_contribution] + j+1){
                        dp[i] = min(dp[i], dp[i-k_contribution] + j+1);
                        lst_character_num[i] = j;
                        lst_k[i] = i-k_contribution;
                    }
                    
                }
            }
        }
        ll min_ans = 1e18;
        ll min_pos = -1;
        for(ll i = 0;i<=k-(n*(n-1)/2-1+n);i++){
            //cout<<"dp["<<i<<"] = "<<dp[i]<<"\n";
            //cout<<"lst_character_num["<<i<<"] = "<<lst_character_num[i]<<"\n";
            //cout<<"lst_k["<<i<<"] = "<<lst_k[i]<<"\n";
            if((k-(n*(n-1)/2-1+n)-i)%(n-1)==0){
                if(min_ans > dp[i]+n+(k-(n*(n-1)/2-1+n)-i)/(n-1)){
                    min_ans = min(min_ans, dp[i]+n+(k-(n*(n-1)/2-1+n)-i)/(n-1));
                    min_pos = i;
                }
                
            }
            
        }
        //cout<<"min_pos = "<<min_pos<<"\n";
        string str_ans = s;
        for(ll i = min_pos;i!=0;i = lst_k[i]){
            str_ans += "1";
            for(ll j = 1;j<=lst_character_num[i];j++){
                str_ans += "0";
            }

        }
        for(ll i = 1;i<=(k-(n*(n-1)/2-1+n)-min_pos)/(n-1);i++){
            str_ans = "0" + str_ans;
        }
        //cout<<min_ans<<"\n";
        cout<<str_ans<<"\n";
        /*string str_ans = s;
        ll cur = n*(n-1)/2-1+n;
        while(cur+n-1<=k){
            cur+=n-1;
            str_ans+="0";
        }
        while(cur<k){
            for(ll i = n;i>=1;i--){
                ll tmp = i*(i+1)/2;
                if(i==n) tmp--;
                if(cur+tmp<=k){
                    cur+=tmp;
                    str_ans="1"+str_ans;
                    for(ll j = 1;j<=i;j++){
                        str_ans="0"+str_ans;
                    }
                }
            }
        }
        cout<<str_ans<<"\n";
        return;
        */
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    // string s = "abcdef";
    // cout << s.substr(1,2) << "\n";
    //cout<<"1: "<<("">"00000")<<"\n";
    //cout<<"2: "<<("">"1")<<"\n";
    cin >> c >> t;
    while(t--){
        cin >> n >> k;
        cin >> s;
        if(c==1 || c==2 || c==3){
            solve123();
        }else if(c==4 || c==5 || c==6){
            solve456();
        }
    }
    return 0;
}
/*
test 1: 0010000000000
test 4: 0000000000100

*/