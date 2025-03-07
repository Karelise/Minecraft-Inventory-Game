#include "TradingState.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->background.load("images/states/villagerState.png");
    this-> paymentContainer = ItemContainer(496,139); // Must Change
    this-> itemForSaleContainer = ItemContainer(496,139); //Must Change
    //vector<int> tradableItems;
    ofImage paymentItem;
    ofImage availableTradeItem;

}

bool TradingState:: canTrade(){return true;}
void TradingState::trade(){}


void TradingState::mouseMoved(int x, int y){}
void TradingState::mousePressed(int x, int y, int button){}
void TradingState::draw(){}
void TradingState::update(){}