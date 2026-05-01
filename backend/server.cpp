#include "httplib.h"
#include <iostream>
#include <string>
using namespace std;

/* ---------------- TRIE ---------------- */

class TrieNode
{
public:
    TrieNode *children[5];
    bool isEnd;

    TrieNode()
    {
        for (int i = 0; i < 5; i++)
            children[i] = nullptr;
        isEnd = false;
    }
};

class GenomeTrie
{
public:
    TrieNode *root;
    GenomeTrie() { root = new TrieNode(); }

    void insert(const string &s)
    {
        TrieNode *node = root;
        for (char c : s)
        {
            switch (c)
            {
            case 'A':
                if (!node->children[0])
                    node->children[0] = new TrieNode();
                node = node->children[0];
                break;
            case 'T':
                if (!node->children[1])
                    node->children[1] = new TrieNode();
                node = node->children[1];
                break;
            case 'G':
                if (!node->children[2])
                    node->children[2] = new TrieNode();
                node = node->children[2];
                break;
            case 'C':
                if (!node->children[3])
                    node->children[3] = new TrieNode();
                node = node->children[3];
                break;
            case 'U':
                if (!node->children[4])
                    node->children[4] = new TrieNode();
                node = node->children[4];
                break;

            default:
                break;
            }
        }
        node->isEnd = true;
    }

    bool search(const string &s)
    {

        TrieNode *node = root;
        for (char c : s)
        {
            switch (c)
            {
            case 'A':
                if (!node->children[0])
                    return false;
                node = node->children[0];
                break;
            case 'T':
                if (!node->children[1])
                    return false;
                node = node->children[1];
                break;
            case 'G':
                if (!node->children[2])
                    return false;
                node = node->children[2];
                break;
            case 'C':
                if (!node->children[3])
                    return false;
                node = node->children[3];
                break;
            case 'U':
                if (!node->children[4])
                    return false;
                node = node->children[4];
                break;
            default:
                return false;
            }
        }
        return true;
    }
};

/* -------------- SERVER --------------- */

int main()
{
    httplib::Server svr;

    // --- CORS preflight handler ---
    svr.Options(R"(.*)", [](const httplib::Request &, httplib::Response &res)
                {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type"); });

    svr.Post("/check", [](const httplib::Request &req, httplib::Response &res)
             {
        
        // CORS header for actual request
        res.set_header("Access-Control-Allow-Origin", "*");

        auto genome_pos = req.body.find("genome");
        auto disease_pos = req.body.find("disease");

        string genome = req.body.substr(genome_pos + 9, 
                        req.body.find("\"", genome_pos + 9) - (genome_pos + 9));
        string disease = req.body.substr(disease_pos + 10, 
                        req.body.find("\"", disease_pos + 10) - (disease_pos + 10));

        GenomeTrie trie;
        trie.insert(genome);

        bool infected = trie.search(disease);

        res.set_content(
            string("{\"infected\":") + (infected ? "true}" : "false}"),
            "application/json"
        ); });

    cout << "Server running at http://localhost:18080 \n";
    svr.listen("localhost", 18080);
    // on CTRL+C, the server will stop gracefully, cleaning up resources.
    if (svr.is_valid())
    {
        cout << "Server is listening.\n";
    }
    else
    {
        cerr << "Error starting server.\n";
    }
}