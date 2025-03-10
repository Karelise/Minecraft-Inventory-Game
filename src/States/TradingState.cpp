#include "TradingState.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->background.load("images/states/villagerState.png");
    this-> paymentContainer1 = ItemContainer(140,210); // Must Change
    this-> paymentContainer2 = ItemContainer(245,210); // Must Change
    this-> itemForSaleContainer = ItemContainer(485,215); //Must Change
    //vector<int> tradableItems;
    ofImage paymentItem;
    ofImage availableTradeItem;

}

bool TradingState:: canTrade(){return true;}
void TradingState::trade(){
        Item newItem = instantiator->getItemFromNumber(2);
        this->itemForSaleContainer.setCurrentItem(newItem);
        Item newItem2 = instantiator->getItemFromNumber(3);
        this->paymentContainer1.setCurrentItem(newItem2);
        Item newItem3 = instantiator->getItemFromNumber(1);
        this-> paymentContainer2.setCurrentItem(newItem3);
}


void TradingState::mouseMoved(int x, int y){
    State::mouseMoved(x,y);

    //check if entered the trading slots=
}
void TradingState::mousePressed(int x, int y, int button){
    State::mousePressed(x,y,button);
    //check if clicked on trading slots
    
}
void TradingState::draw(){
    this->trade();
    this->background.draw(0,0);
    this->paymentContainer1.draw();
    this->paymentContainer2.draw();
    this->itemForSaleContainer.draw();
    this->getPlayer()->draw();
}
void TradingState::update(){}