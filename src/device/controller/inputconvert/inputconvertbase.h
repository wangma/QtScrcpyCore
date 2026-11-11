#ifndef INPUTCONVERTBASE_H
#define INPUTCONVERTBASE_H

#include <QKeyEvent>
#include <QMouseEvent>
#include <QPointer>
#include <QWheelEvent>

#include "controlmsg.h"

class Controller;
class InputConvertBase : public QObject
{
    Q_OBJECT
public:
    InputConvertBase(Controller *controller);
    virtual ~InputConvertBase();

    // the frame size may be different from the real device size, so we need the size
    // to which the absolute position apply, to scale it accordingly
    virtual void mouseEvent(const QMouseEvent *from, const QSize &frameSize, const QSize &showSize) = 0;
    virtual void wheelEvent(const QWheelEvent *from, const QSize &frameSize, const QSize &showSize) = 0;
    virtual void keyEvent(const QKeyEvent *from, const QSize &frameSize, const QSize &showSize) = 0;
    virtual bool isCurrentCustomKeymap()
    {
        return false;
    }

    // 主机侧显示旋转角度（0/90/180/270）：窗口上显示的画面相对视频帧旋转的角度
    // VideoForm 已经把窗口坐标反向映射回未旋转的坐标系，这里记录角度供鼠标位移方向换算使用
    void setDisplayRotation(int rotation);
    int displayRotation() const;

signals:
    void grabCursor(bool grab);

protected:
    void sendControlMsg(ControlMsg *msg);

    // 把 VideoForm 反向映射后的“未旋转坐标系”下的位移，换算成屏幕上实际移动方向的位移
    // （旋转90/270度时窗口宽高互换，位移的x/y分量也需要对应换算）
    QPointF displayDeltaToScreenDelta(const QPointF &delta) const;

    QPointer<Controller> m_controller;
    // Qt reports repeated events as a boolean, but Android expects the actual
    // number of repetitions. This variable keeps track of the count.
    unsigned m_repeat = 0;
    // 主机侧显示旋转角度
    int m_displayRotation = 0;
};

#endif // INPUTCONVERTBASE_H
