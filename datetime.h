#include <stdexcept>
#include <string>
#include <array>

namespace DateTime {
enum class weekday { sunday, monday, tuesday, wednesday, thursday, friday, saturday };
static const std::array<int, 12> days_in_month = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class timediff {
private:
    int m_days;
    int m_hours;
    int m_minutes;
    int m_seconds;

public:
    timediff(int days, int hours, int minutes, int seconds) :
        m_days(days), m_hours(hours), m_minutes(minutes), m_seconds(seconds) {

        if (hours < -23 || hours >= 24) {
            throw std::invalid_argument("hours must be between -23 and 23");
        }
        if (minutes < -59 || minutes >= 60) {
            throw std::invalid_argument("minutes must be between -59 and 59");
        }
        if (seconds < -59 || seconds >= 60) {
            throw std::invalid_argument("seconds must be between -59 and 59");
        }
        normalize();
    }

    int days() const { return m_days; }
    int hours() const { return m_hours; }
    int minutes() const { return m_minutes; }
    int seconds() const { return m_seconds; }

    int total_hours() const { return m_days * 24 + m_hours; }
    int total_minutes() const { return total_hours() * 60 + m_minutes; }
    int total_seconds() const { return m_days * 86400 + m_hours * 3600 + m_minutes * 60 + m_seconds; }

    bool operator==(const timediff& other) const {
        return total_seconds() == other.total_seconds();
    }

    bool operator!=(const timediff& other) const {
        return !(*this == other);
    }

    bool operator<(const timediff& other) const {
        return total_seconds() < other.total_seconds();
    }

    bool operator<=(const timediff& other) const {
        return total_seconds() <= other.total_seconds();
    }

    bool operator>(const timediff& other) const {
        return total_seconds() > other.total_seconds();
    }

    bool operator>=(const timediff& other) const {
        return total_seconds() >= other.total_seconds();
    }

    void normalize() {
        int totalSeconds = m_days * 86400 + m_hours * 3600 + m_minutes * 60 + m_seconds;

        m_days = totalSeconds / 86400;
        totalSeconds = totalSeconds % 86400;

        m_hours = totalSeconds / 3600;
        totalSeconds = totalSeconds % 3600;

        m_minutes = totalSeconds / 60;
        m_seconds = totalSeconds % 60;
    }

    timediff operator+(const timediff& other) const {
        timediff result(m_days + other.m_days,
                       m_hours + other.m_hours,
                       m_minutes + other.m_minutes,
                       m_seconds + other.m_seconds);
        result.normalize();
        return result;
    }

    timediff operator-(const timediff& other) const {
        timediff result(m_days - other.m_days,
                       m_hours - other.m_hours,
                       m_minutes - other.m_minutes,
                       m_seconds - other.m_seconds);

        result.normalize();
        return result;
    }
};


class time {
private:
    int m_hour;
    int m_minute;
    int m_second;

public:
    time(int hour, int minute, int second) : m_hour(hour), m_minute(minute), m_second(second) {
        if (hour < 0 || hour >= 24) {
            throw std::invalid_argument("hours must be between 0 and 23");
        }
        if (minute < 0 || minute >= 60) {
            throw std::invalid_argument("minutes must be between 0 and 59");
        }
        if (second < 0 || second >= 60) {
            throw std::invalid_argument("seconds must be between 0 and 59");
        }
    }


    int hour() const { return m_hour; }
    int minute() const { return m_minute; }
    int second() const { return m_second; }

    void add_seconds(int nb_seconds) {
        int total_seconds = m_hour * 3600 + m_minute * 60 + m_second + nb_seconds;

        if (total_seconds < 0) {
            total_seconds = 0;
        } else if (total_seconds >= 24 * 3600) {
            total_seconds = 23 * 3600 + 59 * 60 + 59;
        }

        m_hour = total_seconds / 3600;
        total_seconds %= 3600;
        m_minute = total_seconds / 60;
        m_second = total_seconds % 60;
    }

    void add_minutes(int nb_minutes) {
        add_seconds(nb_minutes * 60);
    }

    void add_hours(int nb_hours) {
        add_minutes(nb_hours * 60);
    }

    bool operator==(const time& other) const {
        return m_hour == other.m_hour && m_minute == other.m_minute && m_second == other.m_second;
    }

    bool operator!=(const time& other) const {
        return !(*this == other);
    }

    bool operator<(const time& other) const {
        if (m_hour != other.m_hour) { return m_hour < other.m_hour; }
        if (m_minute != other.m_minute) { return m_minute < other.m_minute; }
        return m_second < other.m_second;
    }

    bool operator<=(const time& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const time& other) const {
        return !(*this <= other);
    }

    bool operator>=(const time& other) const {
        return !(*this < other);
    }

    timediff operator-(const time& other) const {
        int this_seconds = m_hour * 3600 + m_minute * 60 + m_second;
        int other_seconds = other.m_hour * 3600 + other.m_minute * 60 + other.m_second;
        int diff_seconds = this_seconds - other_seconds;

        int days = 0;

        int hours = diff_seconds / 3600;
        int minutes = (diff_seconds % 3600) / 60;
        int seconds = diff_seconds % 60;

        return {days, hours, minutes, seconds};
    }
};
std::string to_string(const time&);


class date {
private:
    int m_year;
    int m_month;
    int m_day;

public:
    date (int year, int month, int day) : m_year(year), m_month(month), m_day(day) {
        if (year < 1 || month < 1 || month > 12 || day < 1 || day > 31) {
            throw std::invalid_argument("Invalid date");
        }
        int max_days = (month == 2 && is_leapyear()) ? 29 : days_in_month[month - 1];
        if (day > max_days) {
            throw std::invalid_argument("Invalid day for the month");
        }
    }

    int year() const { return m_year; }
    int month() const { return m_month; }
    int day() const { return m_day; }

    DateTime::weekday weekday() const {
        int y = m_year;
        int m = m_month;
        int d = m_day;

        if (m < 3) {
            m += 12;
            --y;
        }

        int k = y % 100;
        int j = y / 100;
        int h = (d + 13 * (m + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;

        return static_cast <DateTime::weekday>((h + 6) % 7);
    }

    bool is_leapyear() const { return is_leapyear(m_year); }

    void add_days(int nb_days) {
        while (nb_days != 0) {
            int max_days = (m_month == 2 && is_leapyear()) ? 29 : days_in_month[m_month - 1];

            if (nb_days > 0) {  // Handling positive days
                int remaining_days = max_days - m_day;

                if (nb_days <= remaining_days) {
                    m_day += nb_days;
                    break;
                }

                nb_days -= (remaining_days + 1);
                m_day = 1;
                if (++m_month > 12) {
                    m_month = 1;
                    ++m_year;
                }
            } else {
                if (nb_days >= -m_day + 1) {
                    m_day += nb_days;
                    break;
                }

                nb_days += m_day;
                if (--m_month < 1) {
                    m_month = 12;
                    --m_year;
                }
                max_days = (m_month == 2 && is_leapyear()) ? 29 : days_in_month[m_month - 1];
                m_day = max_days;
            }
        }
    }


    date next() const {
        date next_date = *this;
        next_date.add_days(1);
        return next_date;
    }
    date prev() const {
        date prev_date = *this;
        prev_date.add_days(-1);
        return prev_date;
    }

    static bool is_leapyear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    }


    bool operator==(const date& other) const {
        return m_year == other.m_year && m_month == other.m_month && m_day == other.m_day;
    }

    bool operator!=(const date& other) const {
        return !(*this == other);
    }

    bool operator<(const date& other) const {
        if (m_year != other.m_year) { return m_year < other.m_year; }
        if (m_month != other.m_month) { return m_month < other.m_month; }
        return m_day < other.m_day;
    }

    bool operator<=(const date& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const date& other) const {
        return !(*this <= other);
    }

    bool operator>=(const date& other) const {
        return !(*this < other);
    }


    date& operator++() {
        add_days(1);
        return *this;
    }

    date& operator--() {
        add_days(-1);
        return *this;
    }

    date operator++(int) {
        date temp = *this;
        ++(*this);
        return temp;
    }

    date operator--(int) {
        date temp = *this;
        --(*this);
        return temp;
    }


    timediff operator-(const date& other) const {
        date temp1 = *this;
        date temp2 = other;

        int total_days = 0;
        if (*this < other) {
            while (temp1 != temp2) {
                temp1.add_days(1);
                --total_days;
            }
        } else {
            while (temp1 != temp2) {
                temp2.add_days(1);
                ++total_days;
            }
        }

        return {total_days, 0, 0, 0};
    }

};
std::string to_string(const date&);



class datetime {
private:
    date m_date;
    time m_time;

public:
    datetime(int year, int month, int day, int hour = 0, int minute = 0, int second = 0) :
    m_date(year, month, day), m_time(hour, minute, second) {}

    datetime(const date& dt, const time& tm) : m_date(dt), m_time(tm) {}

    int year() const { return m_date.year(); }
    int month() const { return m_date.month(); }
    int day() const { return m_date.day(); }
    int hour() const { return m_time.hour(); }
    int minute() const { return m_time.minute(); }
    int second() const { return m_time.second(); }
    DateTime::weekday weekday() const { return m_date.weekday(); }
    bool is_leapyear() const { return m_date.is_leapyear(); }

    void add_seconds(int nb_seconds) {
        int total_seconds = m_time.hour() * 3600 + m_time.minute() * 60 + m_time.second() + nb_seconds;
        int days_to_add = total_seconds / (24 * 3600);
        total_seconds %= 24 * 3600;

        if (total_seconds < 0) {
            total_seconds += 24 * 3600;
            --days_to_add;
        }

        int hours = total_seconds / 3600;
        int minutes = (total_seconds % 3600) / 60;
        int seconds = (total_seconds % 60 + 60) % 60;

        m_time = time(hours, minutes, seconds);
        add_days(days_to_add);
    }


    void add_minutes(int nb_minutes) {
        add_seconds(nb_minutes * 60);
    }

    void add_hours(int nb_hours) {
        add_minutes(nb_hours * 60);
    }

    void add_days(int nb_days) {
        m_date.add_days(nb_days);
    }

    static bool is_leapyear(int year) { return date::is_leapyear(year); }


    bool operator==(const datetime& other) const {
        return m_date == other.m_date && m_time == other.m_time;
    }

    bool operator!=(const datetime& other) const {
        return !(*this == other);
    }

    bool operator<(const datetime& other) const {
        if (m_date != other.m_date) { return m_date < other.m_date; }
        return m_time < other.m_time;
    }

    bool operator<=(const datetime& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const datetime& other) const {
        return !(*this <= other);
    }

    bool operator>=(const datetime& other) const {
        return !(*this < other);
    }

    datetime operator+(const timediff& ts) const {
        datetime result = *this;
        result.add_seconds(ts.total_seconds());
        return result;
    }

    datetime operator-(const timediff& ts) const {
        datetime result = *this;
        result.add_seconds(-ts.total_seconds());
        return result;
    }

    timediff operator-(const datetime& other) const {
        timediff date_diff = m_date - other.m_date;
        timediff time_diff = m_time - other.m_time;

       return {date_diff.days(), time_diff.hours(), time_diff.minutes(), time_diff.seconds()};
    }


    datetime operator+(int seconds) const {
        datetime result = *this;
        result.add_seconds(seconds);
        return result;
    }

    datetime operator-(int seconds) const {
        datetime result = *this;
        result.add_seconds(-seconds);
        return result;
    }

};
std::string to_string(const datetime&);

}