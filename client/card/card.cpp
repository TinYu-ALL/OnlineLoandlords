#include "card.h"

#include <QDataStream>

Card::Card() {}

Card::Card(CardPoint point, CardSuit suit)
{
    setPoint(point);
    setSuit(suit);
}

void Card::setPoint(CardPoint point)
{
    m_point =  point;
}

void Card::setSuit(CardSuit suit)
{
    m_suit = suit;
}

Card::CardPoint Card::Point() const
{
    return m_point;
}

Card::CardSuit Card::Suit() const
{
    return m_suit;
}

bool lessSort(const Card &c1, const Card &c2)
{
    if(c1.Point()==c2.Point())
    {
        return c1.Suit()<c2.Suit();
    }else
    {
        return c1.Point()<c2.Point();
    }
}

bool greaterSort(const Card &c1, const Card &c2)
{
    if(c1.Point()==c2.Point())
    {
        return c1.Suit()>c2.Suit();
    }else
    {
        return c1.Point()>c2.Point();
    }
}


bool operator ==(const Card &left, const Card &right)
{
    return (left.Point()==right.Point()&&left.Suit()==right.Suit());
}


uint qHash(const Card &card)
{
    return card.Point()*100+card.Suit();
}


bool operator <(const Card &left, const Card &right)
{
    if(left.Point()!=right.Point())
    {
        return left.Point()<right.Point();
    }
    return left.Suit()<right.Suit();
}


QDataStream& operator<<(QDataStream& in, const Card& card)
{
    int suit = static_cast<int>(card.Suit());
    int point = static_cast<int>(card.Point());
    in << suit << point;
    return in;
}
QDataStream &operator>>(QDataStream& out, Card& card)
{
    int suit, point;
    out >> suit >> point;
    card.setSuit(static_cast<Card::CardSuit>(suit));
    card.setPoint(static_cast<Card::CardPoint>(point));
    return out;
}

