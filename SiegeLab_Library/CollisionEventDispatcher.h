#pragma once

class CollisionEventDispatcher
{
	void subscribe(/* listener */);
	void unsubscribe(/*token*/);
	void publish(/*event*/);
};

