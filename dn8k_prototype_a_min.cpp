#include <iostream>
#include <string>
#include <vector>

// API Specification for Minimalist Security Tool Notifier

// Notification Level Enum
enum class NotificationLevel {
    INFO,
    WARNING,
    CRITICAL
};

// Notification Struct
struct Notification {
    std::string message;
    NotificationLevel level;
};

// SecurityToolNotifier Class
class SecurityToolNotifier {
public:
    // Add a notification to the queue
    void notify(const Notification& notification);

    // Clear the notification queue
    void clear();

    // Get the current notification queue
    std::vector<Notification> getNotifications();

    // Set the notification threshold (minimum level to display)
    void setThreshold(NotificationLevel level);

private:
    std::vector<Notification> notificationQueue_;
    NotificationLevel threshold_;
};

// Implementation
void SecurityToolNotifier::notify(const Notification& notification) {
    if (notification.level >= threshold_) {
        notificationQueue_.push_back(notification);
    }
}

void SecurityToolNotifier::clear() {
    notificationQueue_.clear();
}

std::vector<Notification> SecurityToolNotifier::getNotifications() {
    return notificationQueue_;
}

void SecurityToolNotifier::setThreshold(NotificationLevel level) {
    threshold_ = level;
}

int main() {
    SecurityToolNotifier notifier;

    notifier.setThreshold(NotificationLevel::WARNING);

    notifier.notify({ "User logged in successfully", NotificationLevel::INFO });
    notifier.notify({ "Suspicious activity detected", NotificationLevel::WARNING });
    notifier.notify({ "System breached", NotificationLevel::CRITICAL });

    std::vector<Notification> notifications = notifier.getNotifications();

    for (const auto& notification : notifications) {
        std::cout << "Notification: " << notification.message << " (" << (notification.level == NotificationLevel::INFO ? "INFO" : notification.level == NotificationLevel::WARNING ? "WARNING" : "CRITICAL") << ")" << std::endl;
    }

    return 0;
}