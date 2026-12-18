#ifndef QUICKSHELL_BAR_RUNNING_AVERAGE_HPP
#define QUICKSHELL_BAR_RUNNING_AVERAGE_HPP

#include <type_traits>

#include <QtTypes>



namespace QuickshellBar::Utils {

template <typename InternalType, qsizetype tp_size>
class RunningAverage {
public:
    RunningAverage() :
    m_values{},
    m_writeIndex(0ll),
    m_sum(sm_zero) {}

    RunningAverage(const InternalType initialValue) :
    m_values{},
    m_writeIndex(0ll),
    m_sum(sm_zero) {
        for (qsizetype i = 0ll; i < tp_size; ++i) {
            m_values[i] = initialValue;
            m_sum += initialValue;
        }
    }

    template <typename InputType>
    RunningAverage &add(const InputType value) {
        if (std::is_floating_point<InternalType>::value) {
            m_values[m_writeIndex++] = static_cast<InternalType>(value);
            m_writeIndex %= tp_size;

            m_sum = sm_zero;

            for (qsizetype i = 0ll; i < tp_size; ++i) {
                m_sum += m_values[i];
            }
        }
        else {
            m_sum -= m_values[m_writeIndex];
            m_sum += static_cast<InternalType>(value);

            m_values[m_writeIndex++] = static_cast<InternalType>(value);
            m_writeIndex %= tp_size;
        }

        return *this;
    }

    [[nodiscard]] qreal get() const {
        return static_cast<qreal>(m_sum) / static_cast<qreal>(tp_size);
    }

private:
    static constexpr inline InternalType sm_zero = static_cast<InternalType>(0);

    InternalType m_values[tp_size];
    qsizetype m_writeIndex;

    InternalType m_sum;
};

} // namespace QuickshellBar::Utils

#endif
