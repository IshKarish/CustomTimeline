# CustomTimeline
Cool timeline for UE without instead of the annoying blueprints timeline

* To add a thing use AddInterpFloat, then add a curve and an event with float parameter (that float will be the alpha/value for each frame by the curve)
* To set the play rate use SetPlayRate
* Use Play, PlayFromStart, Pause and SetNewTime to do cool stuff
* To make the timeline do it's thing, check in Tick if IsPlaying() then TickTimeline() if true
