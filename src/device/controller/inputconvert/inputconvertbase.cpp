#include "inputconvertbase.h"
#include "controller.h"

InputConvertBase::InputConvertBase(Controller *controller) : QObject(controller), m_controller(controller)
{
    Q_ASSERT(controller);
}

InputConvertBase::~InputConvertBase() {}

void InputConvertBase::sendControlMsg(ControlMsg *msg)
{
    if (msg && m_controller) {
        m_controller->postControlMsg(msg);
    }
}

void InputConvertBase::setDisplayRotation(int rotation)
{
    m_displayRotation = ((rotation % 360) + 360) % 360;
}

int InputConvertBase::displayRotation() const
{
    return m_displayRotation;
}

QPointF InputConvertBase::displayDeltaToScreenDelta(const QPointF &delta) const
{
    // VideoForm::mapInputPos 的逆变换：
    //   90° -> mapped(x, y) = (sy, w - sx)  =>  dx = -dy_mapped, dy = dx_mapped
    //  180° -> mapped(x, y) = (w - sx, h - sy)
    //  270° -> mapped(x, y) = (h - sy, sx) =>  dx = dy_mapped, dy = -dx_mapped
    QPointF screenDelta = delta;
    switch (m_displayRotation) {
    case 90:
        screenDelta = QPointF(-delta.y(), delta.x());
        break;
    case 180:
        screenDelta = QPointF(-delta.x(), -delta.y());
        break;
    case 270:
        screenDelta = QPointF(delta.y(), -delta.x());
        break;
    default:
        break;
    }
    return screenDelta;
}
