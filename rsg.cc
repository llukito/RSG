/**
 * File: rsg.cc
 * ------------
 * Provides the implementation of the full RSG application, which
 * relies on the services of the built-in string, ifstream, vector,
 * and map classes as well as the custom Production and Definition
 * classes provided with the assignment.
 */
 
#include <map>
#include <fstream>
#include "definition.h"
#include "production.h"
#include <cstdlib> // we use it for exit
using namespace std;

const int NUM_OF_VERSIONS = 3;
const int SENTENCE_WIDTH = 70;

/**
 * Takes a reference to a legitimate infile (one that's been set up
 * to layer over a file) and populates the grammar map with the
 * collection of definitions that are spelled out in the referenced
 * file.  The function is written under the assumption that the
 * referenced data file is really a grammar file that's properly
 * formatted.  You may assume that all grammars are in fact properly
 * formatted.
 *
 * @param infile a valid reference to a flat text file storing the grammar.
 * @param grammar a reference to the STL map, which maps nonterminal strings
 *                to their definitions.
 */

static void readGrammar(ifstream& infile, map<string, Definition>& grammar)
{
  while (true) {
    string uselessText;
    getline(infile, uselessText, '{');
    if (infile.eof()) return;  // true? we encountered EOF before we saw a '{': no more productions!
    infile.putback('{');
    Definition def(infile);
    grammar[def.getNonterminal()] = def;
  }
}

/**
 * This function just prints the number of version that we will
 * generate.
 *
 * @param n is index that we are being passed, so we will increase
 *          it by one to make it natural and make sure we print (1-3)
 *
 * I passes n with reference, so we don't make a copy of it and also
 * made is constant, so we don't unintentionally change it
 */

void printVersionNumber(const int& n){
  cout<<endl;
  cout<<"Version #"<< n+1 <<": --------------------------"<<endl;
}

/**
 * This function checks if given string is not terminal.
 * If it returns false, its terminal, which means its usual
 * word and won't be extended
 *
 * @param str is string passed which may be a terminal 
 *            string or non-terminal 
 *
 * I passes str with reference, so we don't make a copy of it and also
 * made is constant, so we don't unintentionally change it
 */

bool isNonTerminal(const string& str){
  return !str.empty() && str.front() == '<' && str.back() == '>';
}

/**
 * This function expands <start> and finally fills result vector
 * with words, which will be later on printed. Notice that it's
 * recursive, cause some production may include non-terminal words themselves
 *
 * @param grammar is our map, which we filled in readGrammar functions
 * @param str is just a string, which may be a terminal or non-terminal
 * @param result is vector, where we store words that will be printed later
 */

void expand(const map<string, Definition>& grammar, const string& str, vector<string>& result){
  if(!isNonTerminal(str)){
    result.push_back(str);
    return;
  }

  if(!grammar.count(str)){
    // we use cerr instead of cout, because it is unbuffered
    cerr << "ERROR: undefined non-terminal referenced: " << str << endl;
    exit(EXIT_FAILURE);
  }

  const Definition& def = grammar.at(str); // its better than grammar[str], cause [] can edit map
  const Production& product = def.getRandomProduction();
  // here auto is Production:const_iterator, we just avoid writing it with auto
  for(auto it = product.begin(); it!=product.end(); it++){
    expand(grammar, *it, result);
  }
}

/**
 * This function needs to make a result vector , then fill it
 * with helper recursive function expand, and return that vector.
 *
 * @param grammar is our map, which we filled in readGrammar functions
 * @param type is string which is <start> 
 *
 * I pass it of course with reference , cause it don't want to make copy
 * of it, but also I use const, so i don't change it unintentionally. That's
 * why i always use const + & , when i just pass to read info and not to edit
 */

vector<string> generateText(const map<string, Definition>& grammar, const string& type){
  vector<string> result;
  expand(grammar, type, result);
  return result;
}

/**
 * This function prints sentences with words. I decided to make
 * each sentence fit in boundaries with sentence width of 70 
 * characters, and also added some new lines between version 
 * headers and actual text so it is easily readable.
 *
 * @param words is vector where words are stored
 */

static void printGeneratedText(const vector<string> &words) {
    cout<<endl;
    string emptyStart = "        "; // at the start of paragraph
    string line;
    line+=emptyStart;
    for (const string& w : words) {
        if (line.size() + 1 + w.size() > SENTENCE_WIDTH) {
            cout << line << endl;
            line.clear();
        } else {
            line += ' ';
        }
        line += w;
    }
    cout << line << endl;
}

/**
 * Performs the rudimentary error checking needed to confirm that
 * the client provided a grammar file.  It then continues to
 * open the file, read the grammar into a map<string, Definition>,
 * and then print out the total number of Definitions that were read
 * in.  You're to update and decompose the main function to print
 * three randomly generated sentences, as illustrated by the sample
 * application.
 *
 * @param argc the number of tokens making up the command that invoked
 *             the RSG executable.  There must be at least two arguments,
 *             and only the first two are used.
 * @param argv the sequence of tokens making up the command, where each
 *             token is represented as a '\0'-terminated C string.
 */

int main(int argc, char *argv[])
{
  if (argc == 1) {
    cerr << "You need to specify the name of a grammar file." << endl;
    cerr << "Usage: rsg <path to grammar text file>" << endl;
    return 1; // non-zero return value means something bad happened 
  }
  
  ifstream grammarFile(argv[1]);
  if (grammarFile.fail()) {
    cerr << "Failed to open the file named \"" << argv[1] << "\".  Check to ensure the file exists. " << endl;
    return 2; // each bad thing has its own bad return value
  }
  
  // things are looking good...
  map<string, Definition> grammar;
  readGrammar(grammarFile, grammar);
  cout << "The grammar file called \"" << argv[1] << "\" contains "
       << grammar.size() << " definitions." << endl;
  
  // we will generate 3 outputs
  for(int i=0; i < NUM_OF_VERSIONS; i++){
    printVersionNumber(i);
    string startType = "<start>"; // generateText takes it as reference 
    vector<string> words = generateText(grammar, startType);
    printGeneratedText(words);
  }

  return 0;
}
