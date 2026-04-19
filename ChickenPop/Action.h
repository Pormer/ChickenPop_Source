#pragma once
#include<functional>

template <typename... Args>
class Action
{
private: 
    using CallbackType = std::function<void(Args...)>;
    using ListenerID = long long;
public:
    template <typename F>
    ListenerID AddListener(F&& callback) {
        ListenerID id = ++m_nextID;
        m_listeners[id] = std::forward<F>(callback);

        return id;
    }

    template <typename C, typename T>
    ListenerID AddListener(C* instance, T callback)
    {
        auto callbackLabda = [instance, callback](Args... args) {
            (instance->*callback)(args...);
        };

        ListenerID id = ++m_nextID;
        m_listeners[id] = callbackLabda;

        return id;
    }

    void RemoveListener(ListenerID id)
    {
        if(m_listeners.find(id) != m_listeners.end())
            m_listeners.erase(id);
    }

    void Invoke(Args... args) const
    {
        auto listenersSnapshot = m_listeners;
        for (const auto& pair : listenersSnapshot)
        {
            if (pair.second)
            {
                pair.second(args...);
            }
        } 
    }
    
    int GetListenerCount() const { return m_listeners.size(); }

    void Clear() {
        m_nextID = 0;
        m_listeners.clear();
    }

private:
    std::map<ListenerID, CallbackType> m_listeners;
    ListenerID m_nextID = 0;
};
