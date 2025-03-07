#include "TradingState.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->background.load("images/states/crafting.png");
    this-> paymentContainer = ItemContainer(496,139); // Must Change
    this-> itemForSaleContainer = ItemContainer(496,139); //Must Change
    //vector<int> tradableItems;
    ofImage paymentItem;
    ofImage availableTradeItem;

}

bool TradingState:: canTrade(){}
void TradingState::trade(){}
void TradingState::keyPressed(int key) { if (key == 'T' || key == 't') trade(); }


void TradingState::mouseMoved(int x, int y){}
void TradingState::mousePressed(int x, int y, int button){}
void TradingState::draw(){}
void TradingState::update(){}