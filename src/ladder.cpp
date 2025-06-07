#include "ladder.h"
#include <iostream>
#include <fstream>
#include <vector>

void error(string word1, string word2, string msg){
    cout<<"Error with : "<<word1<<" and "<<word2<<" "<<msg<<endl;
}
bool edit_distance_within(const std::string& str1, const std::string& str2, int d){
    //ed discussions said to use levenshtein distance algo for this
    vector<vector<int>> nums(str1.size()+1, vector<int>(str2.size()+1));
    int distance =0;
    //put data into 
    for (size_t i=1;i<str1.size()+1; i++){
        nums[i][0] = i;
    }

    for (size_t j=1;j<str2.size()+1; j++){
        nums[0][j] = j;
    }
    for(size_t i=1; i<str1.size()+1;i++){
        for(size_t j =1; j<str2.size()+1; j++){
            //here is the data insertions
            if(str1[i-1]==str2[j-1]){
                distance = 0;
            }
            else{
                distance =1;
            }
            nums[i][j] = min({nums[i-1][j]+1, nums[i][j-1]+1, nums[i-1][j-1]+distance});
        }
    }
    return (nums[str1.size()][str2.size()] <=d);
}
bool is_adjacent(const string& word1, const string& word2){
    return edit_distance_within(word1,word2,1);
}

vector<string> generate_word_ladder(const string& begin_word, const string& end_word, const set<string>& word_list){
    if(word_list.find(end_word)==word_list.end()){
        return {};
    }
    queue<vector<string>> lad_queue;
    lad_queue.push({begin_word});
    set<string> visited;
    visited.insert(begin_word);
    
    while(!lad_queue.empty()){
        vector<string> ladder = lad_queue.front();
        lad_queue.pop();
        string ending = ladder.back();

        for(const string& word: word_list){
            if(is_adjacent(ending, word) && visited.find(word) ==visited.end()){
                visited.insert(word);
                vector<string> ladder_2 = ladder;

                ladder_2.push_back(word);
                if(word==end_word){
                    return ladder_2;
                }
                lad_queue.push(ladder_2);
            }
        }
    }
    return{};

}

void load_words(set<string> & word_list, const string& file_name){
    ifstream file(file_name);
    if(!file){
        error("","", "cannot open file");
    }
    string l;
    for(;getline(file,l);){
        transform(l.begin(),l.end(), l.begin(), ::tolower);
        word_list.insert(l);
    }
}
void print_word_ladder(const vector<string>& ladder){
    if(ladder.empty()){
        cout<<"No word ladder found.\n";
        return;
    }
    cout<<"Word ladder found: ";
    for(size_t i=0;i<ladder.size();i++){
        cout<<ladder[i];
        if(i!=ladder.size()-1){
            cout<<" ";
        }
    }
    cout<<" \n";
}

#define my_assert(e) {cout << #e << ((e) ? " passed": " failed") << endl;}

void verify_word_ladder() {

    set<string> word_list;

    load_words(word_list, "src/words.txt");

    my_assert(generate_word_ladder("cat", "dog", word_list).size() == 4);

    my_assert(generate_word_ladder("marty", "curls", word_list).size() == 6);

    my_assert(generate_word_ladder("code", "data", word_list).size() == 6);

    my_assert(generate_word_ladder("work", "play", word_list).size() == 6);

    my_assert(generate_word_ladder("sleep", "awake", word_list).size() == 8);

    my_assert(generate_word_ladder("car", "cheat", word_list).size() == 4);

}
