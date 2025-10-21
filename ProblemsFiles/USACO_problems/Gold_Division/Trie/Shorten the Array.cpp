#include <bits/stdc++.h>

using namespace std;

class TrieNode{
	public:
	TrieNode* child[2];
	int idx;
	TrieNode(){
		child[0] = child[1] = nullptr;
		idx = -1;
	}
};

class Trie{
	public:
	TrieNode* root;
	
	Trie(){
		root = new TrieNode();
	}
	
	void insert(int num , int id){
		TrieNode* node = root;
		
		for(int i = 31 ;i>=0 ;i--){
			int T = (num >> i) & 1;
			if(!node->child[T]){
				node->child[T] = new TrieNode();
			}
			node = node->child[T];
			node->idx = id;
		}
		node->idx = id;
	}
	
	// Find Max xor value of two pair numbers
	
	int MaxXor(int num , int k){
		TrieNode* node = root;
		int best = -1;
		
		for(int i =31 ;i>=0 ;i--){
			int xbit = (num >> i) & 1;
			int kbit = (k >> i) & 1;
			if(kbit == 0 && node->child[1 ^ xbit]!=nullptr){
				best = max(best , node->child[1 ^ xbit]->idx);
			}
			
			if(kbit == 1)xbit^=1;
			if(node->child[xbit] == nullptr)break;
			node = node->child[xbit];
			if(i == 0)best = max(best , node->idx);
		}
		return best;
	}
	
};

int get_min_idx(vector<int>& a , int k)
{
	Trie trie;
	
	int Min_Xor_ans = INT_MAX;
	
	trie.insert(a[0] , 0);
	
	int n = a.size();
	for(int i =1 ;i<n ;i++){
		int index = trie.MaxXor(a[i] , k);
		Min_Xor_ans = min(Min_Xor_ans , (index == -1 ? INT_MAX : (i - index) + 1));
		trie.insert(a[i] , i);
	}
	
	return (Min_Xor_ans == INT_MAX ? -1 : Min_Xor_ans);		
}

void solve(){
	int n , k ;cin >> n >> k;
	vector<int> a(n);
	for(int i =0;i <n ;i++)cin >> a[i];
	if(k == 0){
		cout << 1 <<"\n";
		return;
	}
	
	cout << get_min_idx(a , k)<<"\n";
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}