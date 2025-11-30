#include <iostream>
#include <vector>
#include <cstdlib>
#include <string>
#include <map>
#include <sstream>
#include <cassert>

class WordleAssistant{
public:
/// a?
    WordleAssistant(int a){
        load_attempt_counter = 0;
        std::string alphabet = "abcdefghijklmnopqrstuvwxyz";
        for(int i = 0; i < a; i++){
            domains.push_back(alphabet);
        }
        int index = 0;
        for(const auto& it : alphabet){
            alphabet_index[it] = index;
            index ++;
        }
    }

    std::vector<std::string> get_domains() const {
        return domains;
    }

    std::map<char,int> get_must_be_present() const {
        return mbp;
    }


    std::map<char, std::map<std::string, std::map<int, std::vector<int>>>> get_load_attempt_logger(){
        return load_attempt_logger;
    }

    bool is_inside_vector(int i, std::vector<int> v){
        for(int j = 0; j < v.size(); j++){
            if(v[j] == i){
                return true;
            }
        }
        return false;
    }



    void symbol_hash(int hash_instance, char letter){

        if(letter_map[letter].find("equal") == letter_map[letter].end() && letter_map[letter].find("plus") == letter_map[letter].end()){
            //since there was no equal or plus instance in this word, but there was a hash, we must eliminate this letter everywhere
            for(int i = 0; i < domains.size(); i++){
                for(int j = 0; j < domains[i].size(); j++){
                    if(j == alphabet_index[letter]){
                        domains[i][j] = '#';
                    }
                }
            }
        }
        else if(letter_map[letter].find("equal") != letter_map[letter].end() && letter_map[letter].find("plus") == letter_map[letter].end()){
            //since there was an equal occurance in the word but no plus occurance, we should eliminate the letter from all instances in the boxes except for the equal instance." << std::endl;
            for(int i = 0; i < domains.size(); i++){
                for(int j = 0; j < domains[i].size(); j++){
                    if(j == alphabet_index[letter] && !is_inside_vector(i, letter_map[letter]["equal"])){
                        domains[i][j] = '#';
                    }
                }
            }
        }
        else if(letter_map[letter].find("equal") == letter_map[letter].end() && letter_map[letter].find("plus") != letter_map[letter].end()){
            //since there was a plus occurance in the word, we should revove only the letter from the box in which the hash instance occured
            for(int i = 0; i < domains.size(); i++){
                for(int j = 0; j < domains[i].size(); j++){
                    if(j == alphabet_index[letter] && i == hash_instance){
                        domains[i][j] = '#';
                    }
                }
            }
        }
        else if(letter_map[letter].find("equal") == letter_map[letter].end() && letter_map[letter].find("plus") == letter_map[letter].end()){
            //since there was a plus occurance in the word, we should revove only the letter from the box in which the hash instance occured
            for(int i = 0; i < domains.size(); i++){
                for(int j = 0; j < domains[i].size(); j++){
                    if(j == alphabet_index[letter] && i == hash_instance){
                        domains[i][j] = '#';
                    }
                }
            }
        }
    }

    void symbol_equal(int equal_instance, char letter){
        if (equal_instance < 0 || equal_instance >= domains.size()) {
            //invalid index
            return;
        }

        for(int i = 0; i < domains[equal_instance].size(); i++){
            if(i != alphabet_index[letter]){
                domains[equal_instance][i] = '#';
            }
        }
    }

    void symbol_plus(int plus_instance, char letter){
        if (plus_instance < 0 || plus_instance >= domains.size()) {
            //invalid index
            return;
        }

        for(int i = 0; i < domains.size(); i++){
            for(int j = 0; j < domains[i].size(); j++){
                if(j == alphabet_index[letter] && (i == plus_instance)){
                    domains[i][j] = '#';
                }
            }
        }
    }

    void load_attempt_logger_assign(char letter_key, std::string symbol_key, int location){
        load_attempt_logger[letter_key][symbol_key][load_attempt_counter].push_back(location);
    }


    void load_attempt(std::pair<std::string, std::string> attempt){
        load_attempt_counter += 1;
        std::string word = attempt.first;
        std::string symbols = attempt.second;
        for(int i = 0; i < attempt.first.size();i++){
            if(symbols[i] == '#'){
                load_attempt_logger_assign(word[i], "hash", i);
                letter_map[word[i]]["hash"].push_back(i);
            }
            else if(symbols[i] == '='){
                letter_occurances[word[i]].push_back({"equal", i});
                load_attempt_logger_assign(word[i], "equal", i);
                letter_map[word[i]]["equal"].push_back(i);
            }
            else if(symbols[i] == '+'){
                letter_occurances[word[i]].push_back({"plus" , i});
                load_attempt_logger_assign(word[i], "plus", i);
                letter_map[word[i]]["plus"].push_back(i);
            }

            if (max_occurance.find(word[i]) == max_occurance.end()) { //initializing max_occurance for every letter
                max_occurance[word[i]] = 0;
            }
            //update max occurance if letter occurances of this word are higher than any previous load attempt
            if(letter_occurances[word[i]].size() > max_occurance[word[i]]){
                mbp[word[i]] = letter_occurances[word[i]].size();
                max_occurance[word[i]] = letter_occurances[word[i]].size();
            }
            else if(max_occurance[word[i]] == 0){ //erase this letter from max occurances because we dont want mbp: 0
                max_occurance.erase(word[i]);
            }
        }

        //executing all the functions after storing all information about symbol occurances in current load attempt
        for(const auto& letters : letter_map){
            int hash_counter = 0;
            int equal_counter = 0;
            int plus_counter = 0;
            for(const auto&symbols : letters.second){
                if(symbols.first == "hash"){
                    for(int i = 0; i < symbols.second.size(); i++){
                        symbol_hash(symbols.second[hash_counter], letters.first);
                        hash_counter ++;
                    }
                }
                else if(symbols.first == "plus"){
                    for(int i = 0; i < symbols.second.size(); i++){
                        symbol_plus(symbols.second[plus_counter], letters.first);
                        plus_counter ++;
                    }
                }
                else if(symbols.first == "equal"){
                    for(int i = 0; i < symbols.second.size(); i++){
                        symbol_equal(symbols.second[equal_counter], letters.first);
                        equal_counter ++;
                    }
                }
            }
        }
        letter_map.clear(); //clearing letter_map to reset EVERY LETTER
        letter_occurances.clear(); //clearing letter occurances to reset EVERY LETTER
    }
    
    /// I can see the effort to perform sophisticated inference and that's good in principle
    /// however your approach to the program overall seems rather overcomplicated perhaps due to not sufficient
    /// planning of design and functional decomposition
    /// this can be noticed in particular in the following function as this is not dependent on how sophisticated
    /// the inference is, but only on the information already available in the domains and in must be present
    /// and the implementation could be considerably more straightforward and readable

    bool compatible_with_attempts(std::string attempt){
        mbp_cross_ref.clear();
        if (attempt.size() != domains.size()) {
            //wrong word length
            return false;
        }

        bool has_been_found = false;
        for(int i = 0; i < domains.size(); i++){
            has_been_found = false;
            if(domains[i].empty()){
                return false;
            }

            for(int j = 0; j < domains[i].size(); j++){
                if(domains[i][j] == attempt[i]){
                    has_been_found = true;
                }
            }
            if(!has_been_found){
                //not compatible because the letter wasn't found in domains
                return false;
            }
        }

        for(int i = 0; i < attempt.size(); i++){
            if(mbp_cross_ref.find(attempt[i]) == mbp_cross_ref.end()){
                mbp_cross_ref[attempt[i]] = 1;
            }
            else{
                mbp_cross_ref[attempt[i]] += 1;
            }
        }

        for(const auto& it : mbp){
            if(mbp_cross_ref[it.first] < it.second){
                //not compatible because it has too little occurances of a specific letter given the mbp map
                return false;
            }
        }
        return true;
    }

private:
    std::vector<std::string> domains;
    std::map<char, int> mbp;
    std::map<char, int> mbp_cross_ref;
    std::map<char, std::vector<std::pair<std::string, int>>> letter_occurances;
    std::map<char, int> max_occurance;
    std::map<char, std::map<std::string, std::map<int, std::vector<int>>>> load_attempt_logger;
    std::map<char, std::map<std::string, std::vector<int>>> letter_map;
    std::map<char, int> alphabet_index;
    int load_attempt_counter;
};

std::string domains_to_str(const std::vector<std::string>& domains){
    std::stringstream out;
    for(const auto& domain : domains){
        out << domain << "\n";
    }
    return out.str();
}
 
std::string must_be_present_to_str(const std::map<char, int>& mbp){
    std::stringstream out;
    out << "{ ";
    for(const auto& mbp_pair : mbp){
        out << "<" << mbp_pair.first << ": " << mbp_pair.second << "> ";
    }
    out << "}";
    out << "\n";
    return out.str();
}

void get_log_results(std::map<char, std::map<std::string, std::map<int, std::vector<int>>>> load_attempt_logger){
    int total = 0;
    for(const auto& letter_maps : load_attempt_logger){
        std::cout << "\nnow printing the log for letter: " << letter_maps.first << "\n" << std::endl;
        for(const auto& symbol_maps : letter_maps.second){
            total = 0;
            std::cout << "\n '" << symbol_maps.first << "'_symbol occurances in each word attempt:\n" << std::endl;
            for(const auto& vectors : symbol_maps.second){
                total += vectors.second.size();
                std::cout << "in word attempt: " << vectors.first << std::endl;
                for(int i = 0; i < vectors.second.size(); i++){
                    std::cout << "index = " << vectors.second[i];
                }
                std::cout << "\n";

            }
            std::cout << "the total number of occurances of " << letter_maps.first << " for symbol: " << symbol_maps.first << " is: " << total << std::endl;
        }
    }
}



//testing
int main2(){ return 0;
    /*WordleAssistant wa8(5);
    std::cout << "now printing initial domains for wa1(5): \n" << std::endl;
    std::cout << domains_to_str(wa8.get_domains()) << "\n" << std::endl;
    wa8.load_attempt({"apple", "#####"});
    std::cout << domains_to_str(wa8.get_domains()) << "\n" << std::endl;
    assert(wa8.compatible_with_attempts("apple") == false);
    assert(wa8.compatible_with_attempts("grape") == false);
    assert(wa8.compatible_with_attempts("chunk") == true);  // No eliminated letters
    std::cout << "now printing what must be present in wa1: \n" << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << "\n" << std::endl;

    WordleAssistant wa24(5);
    std::cout << domains_to_str(wa24.get_domains()) << "\n" << std::endl;
    wa24.load_attempt({"apple", "=####"});
    std::cout << domains_to_str(wa24.get_domains()) << "\n" << std::endl;
    assert(wa24.compatible_with_attempts("ambor") == true);  // 'a' must be at index 0
    assert(wa24.compatible_with_attempts("grape") == false); // 'g' at index 0 is wrong

    WordleAssistant wa3(5);
    std::cout << domains_to_str(wa3.get_domains()) << "\n" << std::endl;
    wa3.load_attempt({"apple", "+####"});
    std::cout << domains_to_str(wa3.get_domains()) << "\n" << std::endl;
    assert(wa3.compatible_with_attempts("grape") == false);  // 'a' exists but not at index 0
    assert(wa3.compatible_with_attempts("apple") == false); // 'a' at index 0 is wrong
    assert(wa3.compatible_with_attempts("melon") == false); // No 'a' present
    assert(wa3.compatible_with_attempts("bantd") == true);

    WordleAssistant wa4(5);
    std::cout << domains_to_str(wa4.get_domains()) << "\n" << std::endl;
    wa4.load_attempt({"crisp", "=##+="});
    std::cout << domains_to_str(wa4.get_domains()) << "\n" << std::endl;
    assert(wa4.compatible_with_attempts("chsmp") == true);   // 'c' at index 0, 'p' somewhere else
    assert(wa4.compatible_with_attempts("crash") == false);  // 'p' missing
    assert(wa4.compatible_with_attempts("crops") == false);  // 'p' at incorrect index

    WordleAssistant wa5(5);
    std::cout << domains_to_str(wa5.get_domains()) << "\n" << std::endl;
    wa5.load_attempt({"apple", "##+##"});
    std::cout << domains_to_str(wa5.get_domains()) << "\n" << std::endl;
    auto mbp = wa5.get_must_be_present();
    assert(mbp['p'] == 1);  // 'p' must appear at least once

    WordleAssistant wa6(6);
    std::cout << domains_to_str(wa6.get_domains()) << "\n" << std::endl;
    wa6.load_attempt({"tables", "#=+###"});
    std::cout << domains_to_str(wa6.get_domains()) << "\n" << std::endl;
    assert(wa6.compatible_with_attempts("tiger") == false);  // 't' eliminated
    assert(wa6.compatible_with_attempts("banon") == false);  // 'a' at incorrect index
    assert(wa6.compatible_with_attempts("abbot") == false);   // 'a' at correct index, 'b' somewhere else

    WordleAssistant wa7(9);
    std::cout << domains_to_str(wa7.get_domains()) << "\n" << std::endl;
    wa7.load_attempt({"taxfrauds", "=+###+##="});
    std::cout << domains_to_str(wa7.get_domains()) << "\n" << std::endl;
    assert(wa7.compatible_with_attempts("tigaanees") == true);
    assert(wa7.compatible_with_attempts("notcompatable") == false);
    assert(wa7.compatible_with_attempts("tpaahgnes") == true);
    assert(wa7.compatible_with_attempts("hello") == false);

    std::cout << "All tests passed successfully!" << std::endl;
    
    WordleAssistant wa2(5);

    std::cout << "\n\n now starting with wa2(5) \n\n" << std::endl;

    wa2.load_attempt({"canoe", "#==+#"});
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());
    std::cout << wa2.compatible_with_attempts("matta") << std::endl;
    

    wa2.load_attempt({"manta", "===##"});
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());
    std::cout << wa2.compatible_with_attempts("mango");

    wa2.load_attempt({"omens", "++#+#"});
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());
    std::cout << wa2.compatible_with_attempts("chase") << std::endl;

    wa2.load_attempt({"moose", "=+###"});
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());
    std::cout << wa2.compatible_with_attempts("mansi") << std::endl;

    WordleAssistant wa1(5);

    wa1.load_attempt({"hello", "+####"});
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());
    std::cout << wa1.compatible_with_attempts("thigh") << std::endl;

    wa1.load_attempt({"chick", "#==##"});
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa1.load_attempt({"shine", "#==##"});
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa1.load_attempt({"thine", "===##"});
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());


    wa1.load_attempt({"thigh", "====="});
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    WordleAssistant wa18(5);

    wa18.load_attempt({"canes", "#++##"});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa18.load_attempt({"canoe", "#++=#"});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa18.load_attempt({"pants", "#++##"});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa18.load_attempt({"anglo", "=+##+"});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa18.load_attempt({"axiom", "====#"});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

    wa18.load_attempt({"axion", "====="});
    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present());
    //get_log_results(wa1.get_load_attempt_logger());

 
    WordleAssistant wa9(5);
 
    wa9.load_attempt({"axaaz", "##=##"});
 
    std::cout << domains_to_str(wa9.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa9.get_must_be_present()) << std::endl;
 
    wa9.load_attempt({"eaoao", "#=##="});
 
    std::cout << domains_to_str(wa9.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa9.get_must_be_present()) << std::endl;
 
 
    WordleAssistant wa10(5);
 
    wa10.load_attempt({"zyzzz", "#=###"});
 
    std::cout << domains_to_str(wa10.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa10.get_must_be_present()) << std::endl;
 
    wa10.load_attempt({"zzyzz", "##=##"});
 
    std::cout << domains_to_str(wa10.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa10.get_must_be_present()) << std::endl;
 
    WordleAssistant wa21(1);
    std::string ay_str = "abcdefghijklmnopqrstuvwxy";
    for(char tmp_c : ay_str){
        std::string tmp_s;
        tmp_s.push_back(tmp_c);
        wa21.load_attempt({tmp_s, "#"});
    }
 
    std::cout << domains_to_str(wa21.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa21.get_must_be_present()) << std::endl;
 

    WordleAssistant wa12(5);
 
    std::cout << wa12.compatible_with_attempts("fzfyx") << std::endl;
    std::cout << wa12.compatible_with_attempts("azyfb") << std::endl;
    std::cout << wa12.compatible_with_attempts("czfcy") << std::endl;
    std::cout << wa12.compatible_with_attempts("fzfcc") << std::endl;
 
    std::pair<std::string, std::string> attempt;
    attempt.first = "azyfb";
    attempt.second = "#=++#";
 
    wa12.load_attempt(attempt);
 
    std::cout << std::endl;
 
    std::cout << wa12.compatible_with_attempts("fzfyx") << std::endl;
    std::cout << wa12.compatible_with_attempts("azyfb") << std::endl;
    std::cout << wa12.compatible_with_attempts("czfcy") << std::endl;
    std::cout << wa12.compatible_with_attempts("fzfcc") << std::endl;*/

 
    /// constructor with the length of the word for this instance of the game
 
    /// this is called WordleAssistant to keep it simple
    /// but by "Wordle" we mean the variation on Wordle
    /// that we consider in this assignment
    /// rather than the actual official Wordle
    WordleAssistant wa1(5);
 
    /// infer the meaning of this information from the log of the printing included below
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
 
    /// preparing input for function load_attempt 
    /// including a word and feedback for that word
    /// the idea is that we played this word and we got this feedback from Wordle or similar
 
    /// I am using on purpose strings that are not actual words in English
    /// (the official Wordle wouldn't let us attempt this as a guess)
    /// to emphasise that we are not concerned with that aspect
    /// as we may be playing a version of Wordle for a different language
    /// or a different dictionary set
 
    /// in the feedback we use these symbols:
    /// # is like grey in Wordle
    /// + is like yellow in Wordle
    /// = is like green in Wordle
 
    std::pair<std::string, std::string> attempt;
    attempt.first = "azyfb";
    attempt.second = "#=++#";
 
    wa1.load_attempt(attempt);
 
    /// consider the log of the printing included below to see how the information has changed
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
 
    /// function get_must_be_present() must return std::map<char, int>
    /// not std::unordered_map<char, int>
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
 
    /// a few examples of using the information in order to assess whether
    /// a certain word is compatible with the information we have so far 
    /// this function must return a bool
    /// which will usually be printed as 1 or 0 as we know
    std::cout << wa1.compatible_with_attempts("fzfyx") << std::endl;
    std::cout << wa1.compatible_with_attempts("azyfb") << std::endl;
    std::cout << wa1.compatible_with_attempts("czfcy") << std::endl;
    std::cout << wa1.compatible_with_attempts("fzfcc") << std::endl;
 
    /// we can also directly write like this, no need for an auxiliary std::pair
    wa1.load_attempt({"cccff", "###++"});
 
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
 
    /// in this case the Wordle-equivalent with which we are playing 
    /// has told us that the word is the correct guess
    wa1.load_attempt({"fzfyx", "====="});
 
    /// we see how the update in information reflects this
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
 
    /// another instance this time with word of length 3
    WordleAssistant wa2(3);
 
    wa2.load_attempt({"aaa", "###"});
    wa2.load_attempt({"cde", "##+"});
    /// of course we should be able to also load more than one attempt
    /// before accessing information 
 
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present()) << std::endl;
 
}