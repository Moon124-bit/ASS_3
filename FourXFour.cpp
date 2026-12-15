#include "FourXFour.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

namespace {
constexpr int WIN_SCORE = 100000;
const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
}

FourXFourBoard::FourXFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    // Starting arrangement shown in the assignment diagram.
    const char start[4][4] = {
        {'O','X','O','X'},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '},
        {'X','O','X','O'}
    };
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c)
            board[r][c] = start[r][c];
    n_moves = 8; // Eight tokens are already on the board.
}

bool FourXFourBoard::has_three(char s) const {
    for (int r=0; r<4; ++r) {
        for (int c=0; c<4; ++c) {
            if (board[r][c] != s) continue;
            for (const auto& d : directions) {
                int r2=r+2*d[0], c2=c+2*d[1];
                if (in_bounds(r2,c2) &&
                    board[r+d[0]][c+d[1]]==s &&
                    board[r2][c2]==s) return true;
            }
        }
    }
    return false;
}

bool FourXFourBoard::update_board(const bgf::Move<char>& move) {
    const int toR=move.get_x(), toC=move.get_y();
    auto origin=move.get_origin();
    if (!origin || !in_bounds(toR,toC)) return false;
    const int fromR=origin->first, fromC=origin->second;
    if (!in_bounds(fromR,fromC) || board[toR][toC]!=BLANK) return false;
    const char symbol=move.get_symbol();
    if ((symbol!='X' && symbol!='O') || board[fromR][fromC]!=symbol) return false;
    const int distance=std::abs(toR-fromR)+std::abs(toC-fromC);
    if (distance!=1) return false; // Orthogonal adjacency only; no diagonal moves.
    board[fromR][fromC]=BLANK;
    board[toR][toC]=symbol;
    ++n_moves;
    return true;
}

bool FourXFourBoard::undo_move(const bgf::Move<char>& move) {
    auto origin=move.get_origin();
    if (!origin || !in_bounds(move.get_x(),move.get_y())) return false;
    int fromR=origin->first, fromC=origin->second;
    if (!in_bounds(fromR,fromC) || board[move.get_x()][move.get_y()]!=move.get_symbol()
        || board[fromR][fromC]!=BLANK) return false;
    board[fromR][fromC]=move.get_symbol();
    board[move.get_x()][move.get_y()]=BLANK;
    --n_moves;
    return true;
}

bool FourXFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourXFourBoard::is_draw(const bgf::Player<char>& player) const {
    char next=(player.get_symbol()=='X') ? 'O' : 'X';
    return get_valid_moves(next).empty();
}

std::unique_ptr<bgf::Board<char>> FourXFourBoard::clone() const {
    return std::make_unique<FourXFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourXFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r=0;r<4;++r) for (int c=0;c<4;++c) {
        if (board[r][c]!=symbol) continue;
        const int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
        for (int k=0;k<4;++k) {
            int nr=r+dr[k], nc=c+dc[k];
            if (in_bounds(nr,nc) && board[nr][nc]==BLANK)
                moves.emplace_back(nr,nc,symbol,r,c);
        }
    }
    return moves;
}

FourXFourAI::FourXFourAI(std::string name,char symbol)
    : bgf::Player<char>(std::move(name),symbol,bgf::PlayerType::AI) {}

char FourXFourAI::opponent() const { return symbol=='X' ? 'O' : 'X'; }

int FourXFourAI::evaluate(const bgf::Board<char>& b) const {
    const auto& g=b.get_board_matrix();
    int score=0;
    const int dirs[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    for(int r=0;r<4;++r) for(int c=0;c<4;++c) {
        for(const auto& d:dirs) {
            int er=r+2*d[0], ec=c+2*d[1];
            if(er<0||er>=4||ec<0||ec>=4) continue;
            int mine=0, theirs=0, empty=0;
            for(int k=0;k<3;++k) {
                char v=g[r+k*d[0]][c+k*d[1]];
                if(v==symbol) ++mine;
                else if(v==opponent()) ++theirs;
                else ++empty;
            }
            if(mine && theirs) continue;
            if(mine==3) score+=900;
            else if(mine==2) score+=35;
            else if(mine==1) score+=5;
            if(theirs==3) score-=900;
            else if(theirs==2) score-=45;
            else if(theirs==1) score-=5;
        }
    }
    return score;
}

int FourXFourAI::minimax(bgf::Board<char>& b,int depth,int alpha,int beta,bool maximizing) const {
    bgf::Player<char> me("AI",symbol,bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent",opponent(),bgf::PlayerType::HUMAN);
    if(b.is_win(me)) return WIN_SCORE+depth;
    if(b.is_win(opp)) return -WIN_SCORE-depth;
    if(depth==0) return evaluate(b);

    char side=maximizing ? symbol : opponent();
    auto moves=b.get_valid_moves(side);
    if(moves.empty()) return maximizing ? -WIN_SCORE/2 : WIN_SCORE/2;

    if(maximizing) {
        int best=std::numeric_limits<int>::min();
        for(const auto& m:moves) {
            if(!b.update_board(m)) continue;
            int value=minimax(b,depth-1,alpha,beta,false);
            b.undo_move(m);
            best=std::max(best,value); alpha=std::max(alpha,best);
            if(beta<=alpha) break;
        }
        return best;
    }
    int best=std::numeric_limits<int>::max();
    for(const auto& m:moves) {
        if(!b.update_board(m)) continue;
        int value=minimax(b,depth-1,alpha,beta,true);
        b.undo_move(m);
        best=std::min(best,value); beta=std::min(beta,best);
        if(beta<=alpha) break;
    }
    return best;
}

std::optional<bgf::Move<char>> FourXFourAI::choose_move() {
    const auto* current=get_board_ptr();
    if(!current) return std::nullopt;
    auto copy=current->clone();
    if(!copy) return std::nullopt;
    auto moves=copy->get_valid_moves(symbol);
    if(moves.empty()) return std::nullopt;

    // Depth-limited alpha-beta search with a positional heuristic.
    constexpr int SEARCH_DEPTH=5;
    int bestScore=std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best;
    for(const auto& m:moves) {
        if(!copy->update_board(m)) continue;
        int score=minimax(*copy,SEARCH_DEPTH-1,
                          std::numeric_limits<int>::min()+1,
                          std::numeric_limits<int>::max(),false);
        copy->undo_move(m);
        if(score>bestScore) { bestScore=score; best=m; }
    }
    return best;
}

FourXFourUI::FourXFourUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>,2> FourXFourUI::setup_players() {
    auto make=[this](const std::string& label,char s)->std::shared_ptr<bgf::Player<char>> {
        std::string name=prompt_player_name(label);
        auto type=prompt_player_type(label);
        if(type==bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name,s);
        if(type==bgf::PlayerType::AI) return std::make_shared<FourXFourAI>(name,s);
        return std::make_shared<bgf::Player<char>>(name,s,bgf::PlayerType::HUMAN);
    };
    return {make("Player X",'X'),make("Player O",'O')};
}

std::optional<bgf::Move<char>> FourXFourUI::get_human_move(const bgf::Player<char>& p) {
    int fr,fc,tr,tc;
    std::cout << "\n" << p.get_name() << " (" << p.get_symbol()
              << "), enter FROM row col then TO row col (0-3): ";
    while(!(std::cin>>fr>>fc>>tr>>tc) || fr<0||fr>3||fc<0||fc>3||tr<0||tr>3||tc<0||tc>3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout<<"Invalid input. Enter four coordinates from 0 to 3: ";
    }
    return bgf::Move<char>(tr,tc,p.get_symbol(),fr,fc);
}
