#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(random_device{}());
int main(){
  freopen("suba.in","w",stdout);
  int T=2;
  cout<<9<<" "<<T<<"\n";
  while(T--){
    int n=3000;
    cout<<n<<"\n";
    deque<int> Q;
    for(int i=1;i<n;i++)
      Q.push_back(i);
    shuffle(Q.begin(),Q.end(),rnd);
    Q.push_front(0);
    for(int i:Q)
      cout<<i<<" ";
    cout<<"\n";
  }
}
