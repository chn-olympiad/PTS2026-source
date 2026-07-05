#include <bits/stdc++.h>
using namespace std;

int test_no, test_num;

int calc_self_k(string s){
    int ans=0;
    for(int i=0;i<s.length();i++){
        for(int j=i;j<s.length();j++){
            if(s > s.substr(i,j-i)){
                ans++;
            }
        }
    }

    return ans-1;
}

//bf

    int calc_pre_0(string full,const string& s){
        int ans = 0;
        full = "0" +full;
        for(int i=1;i<=full.length();i++){
            if(full.substr(0,i) < s && full.substr(0,i) != s){
                ans++;
            }
        }

        return ans;
    }
    int calc_pre_1(string full,const string& s){
        int ans = 0;
        full = "1" +full;
        for(int i=1;i<=full.length();i++){
            if(full.substr(0,i) < s && full.substr(0,i) != s){
                ans++;
            }
        }

        return ans;
    }
    int calc_pro_0(string full,const string& s){
        int ans = 0;
        full = full + "0";
        for(int i=1;i<=full.length();i++){
            if(full.substr(i-1,full.length()-i) < s && full.substr(i-1,full.length()-i) != s){
                ans++;
            }
        }

        return ans;
    }
    int calc_pro_1(string full,const string& s){
        int ans = 0;
        full = full + "1";
        for(int i=1;i<=full.length();i++){
            if(full.substr(i-1,full.length()-i) < s && full.substr(i-1,full.length()-i) != s){
                ans++;
            }
        }

        return ans;
    }


void solve_0(){
    int n,k;
    char temp;
    string s;

    queue<pair<string,int>> q;
    cin>>n>>k;
    cin>>s;
    k-= calc_self_k(s);

    if(k<0){
        cout<<"Impossible"<<endl;
        return;
    }
    if(k==0){
        cout<<s<<endl;
        return;
    }
    if(s=="0"){
        cout<<"Impossible"<<endl;
        return;
    }

    q.push(make_pair(s,0));
    do{
        int tmpk;
        tmpk= q.front().second;
        if(tmpk==k){
            cout<<q.front().first<<endl;
            return;
        }
        if(tmpk<k){
            q.push(make_pair("0"+q.front().first, tmpk+calc_pre_0(q.front().first, s)));
            q.push(make_pair("1"+q.front().first, tmpk+calc_pre_1(q.front().first, s)));
            q.push(make_pair(q.front().first+"0", q.front().second+calc_pro_0(q.front().first, s)));
            q.push(make_pair(q.front().first+"1", q.front().second+calc_pro_1(q.front().first, s)));

        }
        q.pop();
    }while(!q.empty());

    cout<<"Impossible"<<endl;
    return;
}

void solve_B(){

}


int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cin >> test_no >> test_num;

    if(test_no >= 0){
        for(int i=0; i<test_num; i++){
            solve_0();
        }
    }
}
