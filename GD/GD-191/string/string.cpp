#include<iostream>
#include<string>
#include<vector>


constexpr int MAXN=200+3;
constexpr int MAXL=3000+7;
constexpr int MAXK=3000+7;


int N,K;
std::string S;

void slove(int c)
{
	std::cin>>N>>K;
	std::cin>>S;
	
	bool SPB=true;
	for(int i=0;i<N;i++)
		if(S[i]=='1'){
			SPB=0;
			break;
		}
	if(SPB)
	{
		if(N==1||K<N-1){
			std::cout<<"Impossible\n";
			return;
		}
		int rep=K/(N-1),rst=K%(N-1);
		while(rep--) S+='0';
		if(rst){
			S+='1';
			while(rst--) S+='0';
		}
		std::cout<<S<<'\n';
	}
	
	std::cout<<"Impossible\n";
}

int main()
{
    std::cin.sync_with_stdio(false);
    std::cin.tie(nullptr);

    int c,t;std::cin>>c>>t;
    while(t--) slove(c);

    return 0;
}
