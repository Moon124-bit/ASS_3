#include "Pyramid.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

namespace { constexpr int PYR_WIN=10000; }

PyramidBoard::PyramidBoard() : bgf::Board<char>(3,5,BLANK) {}

bool PyramidBoard::valid_cell(int r,int c) const {
    if(!in_bounds(r,c)) return false;
    if(r==0) return c==2;
    if(r==1) return c>=1 && c<=3;
    return r==2;
}

const std::vector<std::array<std::pair<int,int>,3>>& PyramidBoard::winning_lines() {
    static const std::vector<std::array<std::pair<int,int>,3>> lines={
        {{{1,1},{1,2},{1,3}}},
        {{{2,0},{2,1},{2,2}}},
        {{{2,1},{2,2},{2,3}}},
        {{{2,2},{2,3},{2,4}}},
        {{{0,2},{1,1},{2,0}}},
        {{{0,2},{1,2},{2,2}}},
        {{{0,2},{1,3},{2,4}}}
    };
    return lines;
}

bool PyramidBoard::update_board(const bgf::Move<char>& m) {
    int r=m.get_x(),c=m.get_y();
    if(!valid_cell(r,c)||board[r][c]!=BLANK||(m.get_symbol()!='X'&&m.get_symbol()!='O'))
        return false;
    board[r][c]=m.get_symbol(); ++n_moves; return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& m) {
    int r=m.get_x(),c=m.get_y();
    if(!valid_cell(r,c)||board[r][c]!=m.get_symbol()) return false;
    board[r][c]=BLANK; --n_moves; return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& p) const {
    char s=p.get_symbol();
    for(const auto& line:winning_lines()) {
        bool match=true;
        for(const auto& cell:line)
            if(board[cell.first][cell.second]!=s) { match=false; break; }
        if(match) return true;
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves>=9;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;
    for(int r=0;r<3;++r) for(int c=0;c<5;++c)
        if(valid_cell(r,c)&&board[r][c]==BLANK) moves.emplace_back(r,c,s);
    return moves;
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    // The framework prints rectangular matrices; blank out non-existent pyramid cells.
    auto display=board;
    display[0][0]=display[0][1]=display[0][3]=display[0][4]=' ';
    display[1][0]=display[1][4]=' ';
    return display;
}

PyramidAI::PyramidAI(std::string name,char s)
    : bgf::Player<char>(std::move(name),s,bgf::PlayerType::AI) {}
char PyramidAI::opponent() const { return symbol=='X'?'O':'X'; }

int PyramidAI::minimax(bgf::Board<char>& b,int depth,bool maximizing,int alpha,int beta) const {
    bgf::Player<char> me("AI",symbol,bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent",opponent(),bgf::PlayerType::HUMAN);
    if(b.is_win(me)) return PYR_WIN+depth;
    if(b.is_win(opp)) return -PYR_WIN-depth;
    if(b.is_draw(me)||depth==0) return 0;

    char side=maximizing?symbol:opponent();
    auto moves=b.get_valid_moves(side);
    if(maximizing) {
        int best=std::numeric_limits<int>::min();
        for(const auto& m:moves) {
            b.update_board(m);
            int value=minimax(b,depth-1,false,alpha,beta);
            b.undo_move(m);
            best=std::max(best,value); alpha=std::max(alpha,best);
            if(beta<=alpha) break;
        }
        return best;
    }
    int best=std::numeric_limits<int>::max();
    for(const auto& m:moves) {
        b.update_board(m);
        int value=minimax(b,depth-1,true,alpha,beta);
        b.undo_move(m);
        best=std::min(best,value); beta=std::min(beta,best);
        if(beta<=alpha) break;
    }
    return best;
}

std::optional<bgf::Move<char>> PyramidAI::choose_move() {
    const auto* current=get_board_ptr();
    if(!current) return std::nullopt;
    auto copy=current->clone();
    if(!copy) return std::nullopt;
    auto moves=copy->get_valid_moves(symbol);
    if(moves.empty()) return std::nullopt;
    int bestScore=std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best;
    // Full minimax search: at most nine cells, so the complete game tree is manageable.
    for(const auto& m:moves) {
        copy->update_board(m);
        int score=minimax(*copy,8,false,std::numeric_limits<int>::min()+1,
                          std::numeric_limits<int>::max());
        copy->undo_move(m);
        if(score>bestScore) { bestScore=score; best=m; }
    }
    return best;
}

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>,2> PyramidUI::setup_players() {
    auto make=[this](const std::string& label,char s)->std::shared_ptr<bgf::Player<char>> {
        std::string name=prompt_player_name(label);
        auto type=prompt_player_type(label);
        if(type==bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name,s);
        if(type==bgf::PlayerType::AI) return std::make_shared<PyramidAI>(name,s);
        return std::make_shared<bgf::Player<char>>(name,s,bgf::PlayerType::HUMAN);
    };
    return {make("Player X",'X'),make("Player O",'O')};
}

void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& m) const {
    std::cout << "\n          " << m[0][2] << "\n";
    std::cout << "       " << m[1][1] << "   " << m[1][2] << "   " << m[1][3] << "\n";
    std::cout << "    " << m[2][0] << "   " << m[2][1] << "   " << m[2][2]
              << "   " << m[2][3] << "   " << m[2][4] << "\n\n";
    std::cout << "Coordinates: top=(0,2), middle=(1,1..3), base=(2,0..4)\n";
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& p) {
    int r,c;
    std::cout << "\n" << p.get_name() << " (" << p.get_symbol()
              << "), enter row and column: ";
    while(!(std::cin>>r>>c) || !((r==0&&c==2)||(r==1&&c>=1&&c<=3)||(r==2&&c>=0&&c<=4))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout<<"Invalid pyramid cell. Enter a valid row and column: ";
    }
    return bgf::Move<char>(r,c,p.get_symbol());
}
