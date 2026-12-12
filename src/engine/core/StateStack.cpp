#include "engine/core/StateStack.h"
#include "engine/states/MenuState.h"
//#include "state.h"
#include <iostream>

StateStack::StateStack(Application &app):
    app_(app)
{
    changestate_.action=Action::Maintain;
}

void StateStack::push(std::unique_ptr<State> state)
{
    stack_.push_back(std::move(state));
    //std::cout<<"push success\n";
}

void StateStack::pop()
{
    if(!stack_.empty())
    {
        stack_.pop_back();
        //std::cout<<"pop success\n";
    }
}

void StateStack::clear()
{
    stack_.clear();
}

void StateStack::update()
{
    for (auto it = stack_.rbegin(); it != stack_.rend(); ++it)
    {
        (*it)->update();
        if ((*it)->blocksUpdate())
            break;
    }
}

void StateStack::render(sf::RenderWindow& window)
{
    std::vector<State*> renderlist;

    for (auto it = stack_.rbegin(); it != stack_.rend(); ++it) 
    {
        //(*it)->render(window);
        renderlist.emplace_back(it->get());
        if ((*it)->blocksRender())
            break;
    }

    for(auto it=renderlist.rbegin();it!=renderlist.rend();++it)
    {
        (*it)->render(window);
    }
}

void StateStack::pushRequest(std::unique_ptr<State> state)
{
    changestate_.action=Action::Push;
    changestate_.state=std::move(state);
    //std::cout<<"wait for push success\n";
}

void StateStack::popRequest()
{
    changestate_.action=Action::Pop;
}

void StateStack::clearRequest()
{
    changestate_.action=Action::Clear;
}

void StateStack::applyStateChanges()
{
    if(!stack_.empty())
    {
        stack_.back()->switchOffOperation();
    }
    switch(changestate_.action)
    {
        case Action::Push:
        {
            push(std::move(changestate_.state));
            break;
        }
        case Action::Pop:
        {
            if(!stack_.empty())
            {
                pop();
            }
            break;
        }
        case Action::Maintain:
        {
            break;
        }
        case Action::Clear:
        {
            clear();
            push(std::make_unique<MenuState>(app_));
            break;
        }
        default:
        {
            break;
        }
    }
    if(!stack_.empty())
    {
        stack_.back()->switchOnOperation();
    }

    changestate_.action=Action::Maintain;
}

State_Type StateStack::getCurrentState()
{
    if(!stack_.empty())
    {
        return stack_.back()->getStateType();
    }
    else
    {
        return State_Type::Others;
    }
}